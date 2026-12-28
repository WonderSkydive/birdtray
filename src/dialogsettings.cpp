#include <QVBoxLayout>
// Modified in the community Resolute/X11 edition (2026); see CHANGELOG.md.
#include <QFileDialog>
#include <QColorDialog>
#include <QMessageBox>
#include <QtWidgets/QListView>
#include <QtCore/QStandardPaths>
#include <QtSvg/QSvgRenderer>
#include <QPainter>

#include "dialogsettings.h"
#include "modelaccounttree.h"
#include "modelnewemails.h"
#include "utils.h"
#include "autoupdater.h"
#include "mailaccountdialog.h"
#include "birdtrayapp.h"
#include "log.h"

DialogSettings::DialogSettings( QWidget *parent)
    : QDialog(parent), Ui::DialogSettings()
{
    setupUi(this);
    BirdtrayApp* app = BirdtrayApp::get();
    Settings* settings = app->getSettings();

    auto *updates=new QWidget(tabWidget);
    auto *layout=new QVBoxLayout(updates);
    auto *updater=app->getAutoUpdater();
    auto trUpdate=&AutoUpdater::text;
    tabWidget->addTab(updates,trUpdate("Actualizaciones","Updates"));
    noUpdateIndicator->setTextFormat(Qt::PlainText);
    noUpdateIndicator->setWordWrap(true);
    layout->addWidget(noUpdateIndicator);
    checkUpdateOnStartup->setText(trUpdate("Comprobar automáticamente una vez al día","Check automatically once a day"));
    checkUpdateOnStartup->setToolTip(trUpdate("Consulta GitHub Pages al iniciar y mientras Birdtray esté activo.","Checks GitHub Pages at startup and while running."));
    layout->addWidget(checkUpdateOnStartup);
    layout->addWidget(checkUpdateButton);
    auto *notes=new QPushButton(trUpdate("Ver novedades","Release notes"));
    layout->addWidget(notes);
    connect(notes,&QPushButton::clicked,updater,[updater]{updater->openSite(true);});
    auto *site=new QPushButton(trUpdate("Descargas y compatibilidad","Downloads and compatibility"));
    layout->addWidget(site);
    connect(site,&QPushButton::clicked,updater,[updater]{updater->openSite();});
    layout->addStretch();
    auto refresh=[this,updater] { noUpdateIndicator->setText(updater->summary()); };
    connect(updater,&AutoUpdater::displayChanged,this,refresh);
    refresh();
    noUpdateIndicator->show();
    // Show the first tab
    tabWidget->setCurrentIndex( 0 );

    connect( buttonBox, &QDialogButtonBox::accepted, this, &DialogSettings::accept );
    connect( buttonBox, &QDialogButtonBox::rejected, this, &DialogSettings::reject );
    connect( tabWidget, &QTabWidget::currentChanged, this, &DialogSettings::activateTab );

    connect( btnNotificationIcon, &QPushButton::clicked, this, &DialogSettings::buttonChangeIcon );
    connect( btnNotificationIconUnread, &QPushButton::clicked, this, &DialogSettings::buttonChangeUnreadIcon );
    connect(borderWidthSlider, &QSlider::valueChanged, this, &DialogSettings::onBorderWidthChanged);

    connect( treeAccounts, &QTreeView::doubleClicked, this, &DialogSettings::accountEditIndex  );
    connect( btnAccountAdd, &QPushButton::clicked, this, &DialogSettings::accountAdd );
    connect( btnAccountEdit, &QPushButton::clicked, this, &DialogSettings::accountEdit );
    connect( btnAccountRemove, &QPushButton::clicked, this, &DialogSettings::accountRemove );

    connect( treeNewEmails, &QTreeView::doubleClicked, this, &DialogSettings::newEmailEditIndex  );
    connect( btnNewEmailAdd, &QPushButton::clicked, this, &DialogSettings::newEmailAdd );
    connect( btnNewEmailEdit, &QPushButton::clicked, this, &DialogSettings::newEmailEdit );
    connect( btnNewEmailDelete, &QPushButton::clicked, this, &DialogSettings::newEmailRemove );
    
    connect( checkUpdateButton, &QPushButton::clicked,
            this, &DialogSettings::onCheckUpdateButton );
    connect( app->getAutoUpdater(), &AutoUpdater::onCheckUpdateFinished,
            this, &DialogSettings::onCheckUpdateFinished );

    connect( btnShowLogWindow, &QPushButton::clicked, this, &DialogSettings::onShowLogWindow );
    connect( translatorsButton, &QPushButton::clicked, &DialogSettings::onTranslatorsDialog );

    // Setup parameters
    btnNotificationColor->setColor( settings->mNotificationDefaultColor );
    borderColorButton->setColor(settings->mNotificationBorderColor);
    borderWidthSlider->setValue(static_cast<int>(settings->mNotificationBorderWidth) * 2);
    notificationFont->setCurrentFont( settings->mNotificationFont );
    notificationFontWeight->setValue( settings->mNotificationFontWeight * 2 );
    sliderBlinkingSpeed->setValue( settings->mBlinkSpeed == 0 ?
            0 : sliderBlinkingSpeed->maximum() + 1 - static_cast<int>(settings->mBlinkSpeed) );
    boxLaunchThunderbirdAtStart->setChecked( settings->mLaunchThunderbird );
    boxShowHideThunderbird->setChecked( settings->mShowHideThunderbird );
    boxHideWhenMinimized->setChecked( settings->mHideWhenMinimized );
    boxMonitorThunderbirdWindow->setChecked( settings->mMonitorThunderbirdWindow );
    boxRestartThunderbird->setChecked( settings->mRestartThunderbird );
    leThunderbirdProcessName->setText( settings->mThunderbirdProcessName );
    leThunderbirdWindowMatch->setText( settings->mThunderbirdWindowMatch  );
    spinMinimumFontSize->setValue( settings->mNotificationMinimumFontSize );
    spinMinimumFontSize->setMaximum( settings->mNotificationMaximumFontSize - 1 );
    boxHideWindowAtStart->setChecked( settings->mHideWhenStarted );
    boxHideWindowAtRestart->setChecked( settings->mHideWhenRestarted );
    boxStartThunderbirdOnTrayIconClick->setChecked( settings->startClosedThunderbird );
    boxHideWindowAfterManualStart->setChecked( settings->hideWhenStartedManually );
    boxEnableNewEmail->setChecked( settings->mNewEmailMenuEnabled );
    boxBlinkingUsesAlpha->setChecked( settings->mBlinkingUseAlphaTransition );
    checkUpdateOnStartup->setChecked( settings->mUpdateOnStartup );
    boxAllowSuppression->setChecked( settings->mAllowSuppressingUnreads );
    spinUnreadOpacityLevel->setValue( settings->mUnreadOpacityLevel * 100 );
    spinThunderbirdStartDelay->setValue( settings->mLaunchThunderbirdDelay );
    boxShowUnreadCount->setChecked( settings->mShowUnreadEmailCount );
    ignoreMailCountOnStartupBox->setChecked(settings->ignoreUnreadCountOnStart);
    ignoreMailCountOnShowBox->setChecked(settings->ignoreUnreadCountOnShow);
    ignoreMailCountOnHideBox->setChecked(settings->ignoreUnreadCountOnHide);
    onlyShowIconOnNewMail->setChecked(settings->onlyShowIconOnUnreadMessages);
    leProcessRunOnCountChange->setText( settings->mProcessRunOnCountChange );
    boxSupportNonNetwmCompliant->setChecked( settings->mIgnoreNETWMhints );

    if ( settings->mIndexFilesRereadIntervalSec > 0 )
    {
        boxForceReread->setChecked( true );
        spinForceRereadSeconds->setValue( settings->mIndexFilesRereadIntervalSec );
    }
    else
        boxForceReread->setChecked( false );
    spinWatchFileTimerMilliseconds->setValue( static_cast<int>(settings->mWatchFileTimeout) );

    // Form the proper command-line (with escaped arguments if they contain spaces
    QString tbcmdline;
    for ( QString a : settings->mThunderbirdCmdLine )
    {
        if ( !tbcmdline.isEmpty() )
            tbcmdline += ' ';

        if ( a.contains( ' ') && a[0] != '"' )
            tbcmdline += '"' + a + '"';
        else
            tbcmdline += a;
    }

    leThunderbirdCmdLine->setText( tbcmdline );

    if ( settings->mLaunchThunderbird )
        boxStopThunderbirdOnExit->setChecked( settings->mExitThunderbirdWhenQuit );

    // Accounts tab
    mAccountModel = new ModelAccountTree(this, treeAccounts);
    treeAccounts->header()->setSectionResizeMode(QHeaderView::ResizeToContents);
    treeAccounts->setCurrentIndex(mAccountModel->index(0, 0));

    // New emails tab
    mModelNewEmails = new ModelNewEmails( this );
    treeNewEmails->setModel( mModelNewEmails );
    treeNewEmails->setCurrentIndex(mModelNewEmails->index(0, 0));
    
    browserAbout->setHtml(
        QStringLiteral("<h3>%1</h3><p>%2</p><p>%3</p>"
                       "<p><a href='https://github.com/WonderSkydive/birdtray'>%4</a></p>"
                       "<h4>%5</h4><p>Copyright (C) 2018 George Yunaev "
                       "(&lt;<a href='mailto:gyunaev@ulduzsoft.com'>gyunaev@ulduzsoft.com</a>&gt;). "
                       "<a href='https://github.com/gyunaev/birdtray'>%6</a>.</p>"
                       "<p>%7 <a href='https://www.gnu.org/licenses/gpl-3.0.html'>GPLv3</a>. %9</p>"
                       "<p>%8 <a href='https://www.paypal.com/ncp/payment/KWEHYT4HDTARE'>"
                       "Support WonderSkydive</a></p>")
            .arg(tr("Birdtray %1 — Resolute / X11 and Plasma Wayland").arg(Utils::getBirdtrayVersion()),
                 tr("Community edition with unread-mail monitoring and window controls for Thunderbird."),
                 tr("Built on %1 with Qt %2.").arg(QStringLiteral(__DATE__), QStringLiteral(QT_VERSION_STR)),
                 tr("Help and bug reports for this edition"),
                 tr("Credits and license"),
                 tr("Original Birdtray project"),
                 tr("Community edition maintained by WonderSkydive."),
                 tr("If you would like to support the work already done and the maintenance of this community edition, you can contribute here:"),
                 tr("Birdtray is free software and may be used for any purpose, including commercial use.")));

    // Icon
    btnNotificationIcon->setIcon( settings->getNotificationIcon() );
    if (!settings->mNotificationIconUnread.isNull()) {
        boxNotificationIconUnread->setChecked(true);
        btnNotificationIconUnread->setIcon(settings->mNotificationIconUnread);
    } else {
        boxNotificationIconUnread->setChecked(false);
        btnNotificationIconUnread->setDisabled(true);
    }

#if defined (Q_OS_WINDOWS)
    leThunderbirdWindowMatch->hide();
    labelWindowNamePattern->hide();
    boxSupportNonNetwmCompliant->hide();
#else
    processNameLabel->hide();
    leThunderbirdProcessName->hide();
#endif
}

void DialogSettings::accept()
{
    BirdtrayApp* app = BirdtrayApp::get();
    Settings* settings = app->getSettings();
    settings->mNotificationDefaultColor = btnNotificationColor->color();
    settings->mNotificationBorderColor = borderColorButton->color();
    // A width of 100 is way to much, nobody will want to go beyond 50.
    settings->mNotificationBorderWidth = qRound(borderWidthSlider->value() / 2.0);
    settings->mNotificationFont = notificationFont->currentFont();
    settings->mBlinkSpeed = sliderBlinkingSpeed->value() == 0 ?
            0 : sliderBlinkingSpeed->maximum() + 1 - sliderBlinkingSpeed->value();
    settings->mLaunchThunderbird = boxLaunchThunderbirdAtStart->isChecked();
    settings->mShowHideThunderbird = boxShowHideThunderbird->isChecked();
    settings->mThunderbirdCmdLine = Utils::splitCommandLine( leThunderbirdCmdLine->text() );
    settings->mThunderbirdProcessName = leThunderbirdProcessName->text();
    settings->mThunderbirdWindowMatch = leThunderbirdWindowMatch->text();
    settings->mHideWhenMinimized = boxHideWhenMinimized->isChecked();
    settings->mNotificationFontWeight = qMin(99, (int) (notificationFontWeight->value() / 2));
    settings->mExitThunderbirdWhenQuit = boxStopThunderbirdOnExit->isChecked();
    settings->mAllowSuppressingUnreads = boxAllowSuppression->isChecked();

    settings->mMonitorThunderbirdWindow = boxMonitorThunderbirdWindow->isChecked();    
    settings->mNotificationMinimumFontSize = spinMinimumFontSize->value();
    settings->mRestartThunderbird = boxRestartThunderbird->isChecked();
    settings->mHideWhenStarted = boxHideWindowAtStart->isChecked();
    settings->mHideWhenRestarted = boxHideWindowAtRestart->isChecked();
    settings->startClosedThunderbird = boxStartThunderbirdOnTrayIconClick->isChecked();
    settings->hideWhenStartedManually = boxHideWindowAfterManualStart->isChecked();
    settings->mNewEmailMenuEnabled = boxEnableNewEmail->isChecked();
    settings->mBlinkingUseAlphaTransition = boxBlinkingUsesAlpha->isChecked();
    settings->mUpdateOnStartup = checkUpdateOnStartup->isChecked();
    settings->mUnreadOpacityLevel = (double) spinUnreadOpacityLevel->value() / 100.0;
    settings->mLaunchThunderbirdDelay = spinThunderbirdStartDelay->value();
    settings->mShowUnreadEmailCount = boxShowUnreadCount->isChecked();
    settings->ignoreUnreadCountOnStart = settings->mAllowSuppressingUnreads &&
            ignoreMailCountOnStartupBox->isChecked();
    settings->ignoreUnreadCountOnShow = settings->mAllowSuppressingUnreads &&
            ignoreMailCountOnShowBox->isChecked();
    settings->ignoreUnreadCountOnHide = settings->mAllowSuppressingUnreads &&
            ignoreMailCountOnHideBox->isChecked();
    settings->onlyShowIconOnUnreadMessages = onlyShowIconOnNewMail->isChecked();
    settings->mProcessRunOnCountChange = leProcessRunOnCountChange->text();
    settings->mIgnoreNETWMhints = boxSupportNonNetwmCompliant->isChecked();

    settings->setNotificationIcon(btnNotificationIcon->icon().pixmap( settings->mIconSize ));

    if ( boxNotificationIconUnread->isChecked() )
        settings->mNotificationIconUnread = btnNotificationIconUnread->icon().pixmap( settings->mIconSize );
    else
        settings->mNotificationIconUnread = QPixmap();

    if ( boxForceReread->isChecked() )
        settings->mIndexFilesRereadIntervalSec = spinForceRereadSeconds->value();
    else
        settings->mIndexFilesRereadIntervalSec = 0;
    
    settings->mWatchFileTimeout = spinWatchFileTimerMilliseconds->value();

    mModelNewEmails->applySettings();
    mAccountModel->applySettings();

    QDialog::accept();
}

void DialogSettings::onCheckUpdateFinished(bool foundUpdate, const QString &errorString) {
    Q_UNUSED(foundUpdate)
    Q_UNUSED(errorString)
    checkUpdateButton->setText(tr("Check now"));
    checkUpdateButton->setEnabled(true);
}

void DialogSettings::accountAdd()
{
    if ( QGuiApplication::keyboardModifiers() & Qt::ShiftModifier &&
               QGuiApplication::keyboardModifiers() & Qt::ControlModifier )
    {
        QStringList files = QFileDialog::getOpenFileNames(
                nullptr, tr("Choose one or more MSF files"), "", tr("Mail Index (*.msf)"));
        if (files.isEmpty()) {
            return;
        }
        for (const QString &file : files) {
            mAccountModel->addAccount(file, btnNotificationColor->color());
        }
    }
    else
    {
        MailAccountDialog accountDialog(this, btnNotificationColor->color());
        if (accountDialog.exec() != QDialog::Accepted) {
            return;
        }
        QString path;
        QColor color;
        QList<std::tuple<QString, QColor>> accountInfoList;
        accountDialog.getSelectedAccounts(accountInfoList);
        for (const std::tuple<QString, QColor> &accountInfo : accountInfoList) {
            std::tie(path, color) = accountInfo;
            mAccountModel->addAccount(path, color);
        }
    }

    treeAccounts->setCurrentIndex(mAccountModel->index(mAccountModel->rowCount() - 1, 0));
}

void DialogSettings::accountEdit()
{
    if ( treeAccounts->currentIndex().isValid() )
        accountEditIndex( treeAccounts->currentIndex() );
}

void DialogSettings::accountEditIndex(const QModelIndex &index)
{
    if (!index.isValid()) {
        return;
    }
    QString path;
    QColor color;
    mAccountModel->getAccount(index, path, color);
    color = QColorDialog::getColor(color, this);
    if (color.isValid()) {
        mAccountModel->editAccount(index, path, color);
    }
}

void DialogSettings::accountRemove()
{
    QModelIndex index = treeAccounts->currentIndex();

    if ( !index.isValid() )
        return;

    mAccountModel->removeAccount( index );
}

void DialogSettings::newEmailAdd() {
    if (mModelNewEmails->add()) {
        treeNewEmails->setCurrentIndex(mModelNewEmails->index(mModelNewEmails->rowCount() -1, 0));
    }
}

void DialogSettings::newEmailEdit()
{
    newEmailEditIndex( treeNewEmails->currentIndex() );
}

void DialogSettings::newEmailEditIndex(const QModelIndex &index)
{
    mModelNewEmails->edit( index );
}

void DialogSettings::newEmailRemove()
{
    mModelNewEmails->remove( treeNewEmails->currentIndex() );
}

void DialogSettings::onCheckUpdateButton() {
    checkUpdateButton->setText(tr("Checking..."));
    checkUpdateButton->setEnabled(false);
    BirdtrayApp::get()->getAutoUpdater()->checkForUpdates();
}

void DialogSettings::onShowLogWindow()
{
    Log::showLogger();
}

void DialogSettings::buttonChangeIcon()
{
    if ( (QApplication::keyboardModifiers() & Qt::CTRL) != 0 )
    {
        // Reset default icon
        QPixmap temp;

        if ( temp.load( ":res/thunderbird.png" ) )
            btnNotificationIcon->setIcon( temp );

        return;
    }

    changeIcon( btnNotificationIcon );
}

void DialogSettings::buttonChangeUnreadIcon()
{
    changeIcon( btnNotificationIconUnread );
}

void DialogSettings::onBorderWidthChanged(int value) {
    borderWidthLabel->setText(value == 0 ? tr("None") : QString::number(value) + '%');
}

void DialogSettings::onTranslatorsDialog() {
    QFile translatorsListFile(":/res/translators.md");
    translatorsListFile.open(QFile::ReadOnly);
    QString translatorsList = QTextStream(&translatorsListFile).readAll();
    translatorsListFile.close();
    translatorsList.replace("# Active maintainers", "# " + tr("Active maintainers"))
                   .replace("# Contributors", "# " + tr("Contributors"));
    translatorsList += QStringLiteral("\n\n# %1\n\n- @WonderSkydive\n")
                           .arg(tr("Community edition"));
    QDialog translatorsDialog;
    translatorsDialog.resize(400, 300);
    translatorsDialog.setWindowTitle(tr("Translators"));
    QHBoxLayout layout(&translatorsDialog);
    QTextBrowser content(&translatorsDialog);
    content.setOpenExternalLinks(true);
#if QT_VERSION >= QT_VERSION_CHECK(5, 14, 0)
    content.setMarkdown(Utils::formatGithubMarkdown(translatorsList));
#else
    content.setText(Utils::formatGithubMarkdown(translatorsList));
#endif
    layout.addWidget(&content);
    translatorsDialog.setLayout(&layout);
    translatorsDialog.exec();
}


void DialogSettings::changeIcon(QToolButton *button)
{
    QString e = QFileDialog::getOpenFileName( 0,
                                              tr("Choose the new icon"),
                                              "",
                                              tr("Images (*.png *.svg *.svgz)") );

    if ( e.isEmpty() )
        return;

    Settings* settings = BirdtrayApp::get()->getSettings();
    QPixmap icon;

    if (e.endsWith(".svg", Qt::CaseInsensitive) ||
            e.endsWith(".svgz", Qt::CaseInsensitive))
    {
        QImage image(settings->mIconSize.width(), settings->mIconSize.height(), QImage::Format_ARGB32);
        image.fill(QColor(255, 255, 255, 0));

        QSvgRenderer svg;
        if (! svg.load(e) )
        {
            QMessageBox::critical(nullptr, tr("Invalid icon"),
                                  tr("Could not load the icon from this file."));
            return;
        }

        QPainter painter(&image);
        svg.render(&painter);

        icon = QPixmap::fromImage(image);
    }
    else
    {
        if (!icon.load( e )) {
            QMessageBox::critical(nullptr, tr("Invalid icon"),
                                  tr("Could not load the icon from this file."));
            return;
        }
        if (Utils::pixmapToString(icon).isEmpty()) {
            QMessageBox::critical(nullptr, tr("Invalid icon"),
                    tr("Could not load the icon from this file. Try saving the image in a different format."));
            return;
        }
        // Force scale icon to the expected size
        icon = icon.scaled(settings->mIconSize.width(), settings->mIconSize.height(),
                    Qt::KeepAspectRatio, Qt::SmoothTransformation);
    }
    button->setIcon(icon);
}

void DialogSettings::activateTab(int tabIndex)
{
    // #1 is the Accounts tab
    if (tabIndex == 4) {
        noUpdateIndicator->show();
    }
}
