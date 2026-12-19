#include "p5mlanguage.h"

#include <QCoreApplication>
#include <QLocale>
#include <QTranslator>

static const char *const kSupported[] = { "en", "es", "zh_CN", "hi" };

QString p5mResolveLanguage(const QString &choice)
{
	for (const char *code : kSupported)
		if (choice == QLatin1String(code))
			return choice;
	// Automatic: the first of the user's preferred languages that we have,
	// in the order set in System Settings. Any Chinese gets Simplified.
	for (const QString &tag : QLocale::system().uiLanguages()) {
		const QString t = tag.toLower();
		if (t.startsWith(QLatin1String("en")))
			return QStringLiteral("en");
		if (t.startsWith(QLatin1String("es")))
			return QStringLiteral("es");
		if (t.startsWith(QLatin1String("zh")))
			return QStringLiteral("zh_CN");
		if (t.startsWith(QLatin1String("hi")))
			return QStringLiteral("hi");
	}
	return QStringLiteral("en");
}

void p5mApplyLanguage(const QString &choice)
{
	static QTranslator *translator = nullptr;
	if (translator) {
		QCoreApplication::removeTranslator(translator);
		delete translator;
		translator = nullptr;
	}
	const QString lang = p5mResolveLanguage(choice);
	if (lang == QLatin1String("en"))
		return; // the source texts are English
	auto *t = new QTranslator(QCoreApplication::instance());
	if (t->load(QStringLiteral(":/i18n/p5m_%1.qm").arg(lang))) {
		QCoreApplication::installTranslator(t);
		translator = t;
	} else {
		delete t;
	}
}
