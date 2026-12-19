// SPDX-License-Identifier: AGPL-3.0-only
// P5M for Mac (https://github.com/beecrepaldi-afk/P5M-mac): draws the DMG
// window background with the install steps. Run: swift mac/dmg/p5m_dmg_background.swift
// Makes mac/dmg/p5m-dmg-background.tiff (1x and 2x), laid out for the
// 600x372 window p5m_make_dmg opens (icons at x 150 and 450, y 140).
import AppKit

let size = NSSize(width: 600, height: 372)
let out = URL(fileURLWithPath: CommandLine.arguments.count > 1 ? CommandLine.arguments[1] : "mac/dmg")

func render(scale: CGFloat) -> NSBitmapImageRep {
    let rep = NSBitmapImageRep(bitmapDataPlanes: nil, pixelsWide: Int(size.width * scale), pixelsHigh: Int(size.height * scale),
                               bitsPerSample: 8, samplesPerPixel: 4, hasAlpha: true, isPlanar: false,
                               colorSpaceName: .deviceRGB, bytesPerRow: 0, bitsPerPixel: 0)!
    rep.size = size
    NSGraphicsContext.saveGraphicsState()
    NSGraphicsContext.current = NSGraphicsContext(bitmapImageRep: rep)
    // Background: dark, slight vertical gradient.
    NSGradient(starting: NSColor(calibratedWhite: 0.16, alpha: 1), ending: NSColor(calibratedWhite: 0.09, alpha: 1))!
        .draw(in: NSRect(origin: .zero, size: size), angle: -90)
    // Arrow between the two icons (flipped y: window y 140 -> 372-140).
    let y = size.height - 140
    let arrow = NSBezierPath()
    arrow.move(to: NSPoint(x: 240, y: y)); arrow.line(to: NSPoint(x: 350, y: y))
    arrow.lineWidth = 6; arrow.lineCapStyle = .round
    NSColor(calibratedRed: 0.78, green: 0.92, blue: 0.35, alpha: 1).setStroke(); arrow.stroke()
    let head = NSBezierPath()
    head.move(to: NSPoint(x: 366, y: y)); head.line(to: NSPoint(x: 342, y: y + 16)); head.line(to: NSPoint(x: 342, y: y - 16)); head.close()
    NSColor(calibratedRed: 0.78, green: 0.92, blue: 0.35, alpha: 1).setFill(); head.fill()
    // Steps.
    let para = NSMutableParagraphStyle(); para.alignment = .center; para.lineSpacing = 3
    let title: [NSAttributedString.Key: Any] = [.font: NSFont.systemFont(ofSize: 15, weight: .semibold), .foregroundColor: NSColor.white, .paragraphStyle: para]
    let body: [NSAttributedString.Key: Any] = [.font: NSFont.systemFont(ofSize: 12.5), .foregroundColor: NSColor(calibratedWhite: 0.78, alpha: 1), .paragraphStyle: para]
    NSAttributedString(string: "Drag P5M onto Applications, then open it", attributes: title)
        .draw(in: NSRect(x: 20, y: 86, width: 560, height: 22))
    NSAttributedString(string: "If macOS says it can't be opened: open System Settings \u{203A} Privacy & Security,\nscroll down and click Open Anyway. You only do this once: updates install from the app.",
                       attributes: body).draw(in: NSRect(x: 20, y: 30, width: 560, height: 50))
    NSGraphicsContext.restoreGraphicsState()
    return rep
}

let reps = [render(scale: 1), render(scale: 2)]
let tiff = NSBitmapImageRep.tiffRepresentationOfImageReps(in: reps, using: .lzw, factor: 0)!
try! tiff.write(to: out.appendingPathComponent("p5m-dmg-background.tiff"))
print("wrote", out.appendingPathComponent("p5m-dmg-background.tiff").path)
