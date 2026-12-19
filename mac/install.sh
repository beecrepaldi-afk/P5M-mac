#!/bin/bash
# SPDX-License-Identifier: AGPL-3.0-only
# P5M for Mac installer (https://github.com/beecrepaldi-afk/P5M-mac).
#
#   curl -fsSL https://raw.githubusercontent.com/beecrepaldi-afk/P5M-mac/mac/mac/install.sh | bash
#
# Downloads the newest P5M release from GitHub, checks its SHA-256 against
# the digest GitHub publishes for the file, checks the app's code signature,
# and puts P5M.app in /Applications (or ~/Applications when /Applications
# isn't writable). Files fetched with curl carry no quarantine mark, so
# macOS opens the app without the "can't be opened" prompt.
# Nothing else is touched: no sudo, no settings, no background services.
set -euo pipefail

P5M_REPO="beecrepaldi-afk/P5M-mac"
P5M_API="https://api.github.com/repos/$P5M_REPO/releases/latest"

say() { printf '\033[1m%s\033[0m\n' "$*"; }
fail() { printf 'P5M install: %s\n' "$*" >&2; exit 1; }

[ "$(uname -s)" = Darwin ] || fail "this installer is for macOS."
[ "$(uname -m)" = arm64 ] || fail "P5M needs a Mac with Apple silicon."

work="$(mktemp -d -t p5m-install)"
trap 'rm -rf "$work"' EXIT

say "Looking up the newest P5M release..."
curl -fsSL -H "Accept: application/vnd.github+json" "$P5M_API" -o "$work/release.json" \
	|| fail "couldn't reach GitHub."

# JSON is read with JavaScript for Automation, which every Mac has.
read -r tag url digest < <(osascript -l JavaScript -e '
	function run(argv) {
		const r = JSON.parse($.NSString.stringWithContentsOfFileEncodingError(argv[0], $.NSUTF8StringEncoding, null).js);
		const a = (r.assets || []).find(x => /^P5M-.*\.zip$/.test(x.name));
		return a ? [r.tag_name, a.browser_download_url, (a.digest || "").replace(/^sha256:/, "")].join(" ") : "";
	}' "$work/release.json")
[ -n "${url:-}" ] || fail "the newest release has no P5M ZIP."
[ -n "${digest:-}" ] || fail "GitHub published no checksum for $tag; download it from the release page instead."

say "Downloading P5M $tag..."
curl -fL --progress-bar "$url" -o "$work/P5M.zip" || fail "download failed."

got="$(shasum -a 256 "$work/P5M.zip" | cut -d' ' -f1)"
[ "$got" = "$digest" ] || fail "checksum mismatch (expected $digest, got $got). Nothing was installed."

ditto -x -k "$work/P5M.zip" "$work/out"
app="$(find "$work/out" -maxdepth 1 -name '*.app' -print -quit)"
[ -n "$app" ] || fail "the ZIP has no app inside."
codesign --verify --deep --strict "$app" 2>/dev/null || fail "the app's signature doesn't verify. Nothing was installed."

dest="${P5M_INSTALL_DIR:-/Applications}"
[ -w "$dest" ] || { dest="$HOME/Applications"; mkdir -p "$dest"; }

if pgrep -f "$dest/P5M.app/Contents/MacOS/" >/dev/null 2>&1; then
	say "Closing the running P5M..."
	osascript -e 'tell application id "io.github.beecrepaldi-afk.p5m.mac" to quit' >/dev/null 2>&1 || true
	sleep 2
fi

rm -rf "$dest/P5M.app.p5m-new"
ditto "$app" "$dest/P5M.app.p5m-new"
rm -rf "$dest/P5M.app"
mv "$dest/P5M.app.p5m-new" "$dest/P5M.app"
xattr -dr com.apple.quarantine "$dest/P5M.app" 2>/dev/null || true

say "P5M $tag is installed in $dest."
[ -n "${P5M_NO_OPEN:-}" ] || open "$dest/P5M.app"
