#pragma once
#include <QString>

// P5M: interface language. Choices: "auto" (the Mac's preferred languages),
// "en", "es", "zh_CN", "hi". Translations live in :/i18n/p5m_<code>.qm.
QString p5mResolveLanguage(const QString &choice);
void p5mApplyLanguage(const QString &choice);
