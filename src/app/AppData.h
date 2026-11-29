// The app data folder: chosen by the user at first run (or "don't keep app data": a temporary folder deleted on
// close). The choice itself is remembered where the app can find it before anything else is opened:
// Windows registry HKCU\Software\<org>\<app>\DataFolder, elsewhere ~/.config/<app>/data_folder.
#pragma once

#include <QString>

class QWidget;

namespace appdata {

QString suggestedFolder();
QString rememberedChoice();                 // empty if never chosen; "<none>" for "don't keep"
void rememberChoice(const QString& folder);
// Resolve the folder to use: --data-folder override, the remembered choice, or ask (first run).
// Returns an empty string if the user cancelled the first-run dialog.
QString resolve(const QString& override, QWidget* parent);
// The settings file of the folder already chosen (or given with --data-folder), without asking anything; empty
// before the first-run choice and for "don't keep". Read at start for the language, before any window opens.
QString knownSettingsFile(const QString& override);
bool isTemporary();
bool usesOverride();                        // this run's folder came from --data-folder (portable use, tests)
// File > Settings > Start Over: forget the folder choice, so the next start asks again (the welcome window).
// Does nothing while --data-folder is in use: that folder is the caller's choice, not the remembered one.
void forgetChoice();
QString settingsFile();                     // <folder>/settings.json
QString folder();
// File > Settings > Change app data folder: ask, move settings.json, remember. False if cancelled.
bool change(QWidget* parent, QString* message);

// The app was called APP_OLD_NAME before 2026-11-29. At the first start under the new name (nothing remembered
// yet), the old name's choice is taken over: a folder named after the old name is copied to one named after the
// new name beside it (the old one stays as it is), any other folder is kept. Not for --data-folder runs.
struct TakenOver {
    bool any = false;        // there was a choice under the old name
    QString from, to;        // the old folder and the one used now (the same if kept; empty for "don't keep")
};
TakenOver takeOverOldName();
// A line for the Activity log about it, in the app's language (empty if nothing was taken over)
QString describe(const TakenOver& t);
// The folder to use instead of `oldFolder` (copying it there first when it's named after the old name); the old
// folder itself if it can't be copied. Exposed for tests.
QString adoptOldFolder(const QString& oldFolder);

}  // namespace appdata
