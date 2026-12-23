#include "mainwindow.h"
#include <QMessageBox>
#include <QPoint>
#include <QFont>
#include <QtMath>
#include <QGraphicsDropShadowEffect>

namespace
{
// Palette
const char *BG_TOP      = "#0b1020";
const char *BG_BOTTOM   = "#17102e";
const char *ACCENT      = "#7c3aed";
const char *ACCENT_SOFT = "#a78bfa";

QString gradient(const QString &top, const QString &bottom)
{
    return QString("qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 %1, stop:1 %2)")
    .arg(top, bottom);
}

void addGlow(QWidget *w, const QColor &color, int blur = 22)
{
    auto *fx = new QGraphicsDropShadowEffect(w);
    fx->setBlurRadius(blur);
    fx->setOffset(0, 2);
    fx->setColor(color);
    w->setGraphicsEffect(fx);
}

QString panelButtonStyle(const QString &top, const QString &bottom,
                         const QString &hoverTop, const QString &hoverBottom,
                         const QString &textColor, const QString &border,
                         const QString &hoverBorder)
{
    return QString(
               "QPushButton { background: %1; color: %2; border: 1px solid %3; border-radius: 10px; "
               "font-weight: 800; font-size: 12px; letter-spacing: 1px; padding: 5px 14px; }"
               "QPushButton:hover { background: %4; border-color: %5; }"
               "QPushButton:pressed { background: %6; padding-top: 7px; }")
        .arg(gradient(top, bottom), textColor, border,
             gradient(hoverTop, hoverBottom), hoverBorder,
             gradient(bottom, bottom));
}
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Minesweeper");
    setStyleSheet(
        QString("QMainWindow { background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 %1, stop:1 %2); }"
                "QWidget#central { background: transparent; color: #f8fafc; }"
                "QToolTip { background-color: #1e1b4b; color: #e0e7ff; border: 1px solid %3; padding: 4px; }")
            .arg(BG_TOP, BG_BOTTOM, ACCENT));

    centralWidget = new QWidget(this);
    centralWidget->setObjectName("central");
    setCentralWidget(centralWidget);

    mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(24, 20, 24, 24);
    mainLayout->setSpacing(18);

    QLabel *titleLabel = new QLabel("💣  M I N E S W E E P E R  🚩", centralWidget);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet(
        QString("QLabel { color: %1; font-size: 22px; font-weight: 900; letter-spacing: 3px; "
                "background: transparent; }").arg(ACCENT_SOFT));
    addGlow(titleLabel, QColor(124, 58, 237, 200), 30);
    mainLayout->addWidget(titleLabel);

    topPanelLayout = new QHBoxLayout();
    topPanelLayout->setSpacing(12);

    difficultyComboBox = new QComboBox(this);
    difficultyComboBox->addItem("Easy (9x9)");
    difficultyComboBox->addItem("Medium (16x16)");
    difficultyComboBox->addItem("Hard (30x16)");
    difficultyComboBox->setStyleSheet(
        QString("QComboBox { background: %1; color: #f1f5f9; border: 1px solid #3b3f66; border-radius: 10px; "
                "padding: 5px 12px; font-weight: 800; font-size: 12px; }"
                "QComboBox:hover { border-color: %2; }"
                "QComboBox::drop-down { border: 0px; width: 22px; }"
                "QComboBox QAbstractItemView { background-color: #1a1740; color: #f1f5f9; "
                "border: 1px solid %3; selection-background-color: %3; outline: 0; }")
            .arg(gradient("#26254d", "#1a1940"), ACCENT_SOFT, ACCENT));
    difficultyComboBox->setFixedHeight(40);
    difficultyComboBox->setFixedWidth(150);
    difficultyComboBox->setToolTip("Choose difficulty");

    newGameButton = new QPushButton("⟳  NEW GAME", this);
    newGameButton->setStyleSheet(
        panelButtonStyle("#8b5cf6", "#6d28d9", "#a78bfa", "#7c3aed", "#ffffff", "#a78bfa", "#ddd6fe"));
    newGameButton->setFixedHeight(40);
    newGameButton->setFixedWidth(135);
    newGameButton->setCursor(Qt::PointingHandCursor);
    newGameButton->setToolTip("Start a new game");
    addGlow(newGameButton, QColor(124, 58, 237, 150), 20);

    hintButton = new QPushButton("💡 Hint", this);
    hintButton->setStyleSheet(
        panelButtonStyle("#2a2650", "#1c1a3d", "#38336a", "#26224e", "#fde047", "#5b5499", "#facc15"));
    hintButton->setFixedHeight(40);
    hintButton->setFixedWidth(115);
    hintButton->setCursor(Qt::PointingHandCursor);
    hintButton->setToolTip("Reveal the location of a mine");

    timerLabel = new QLabel("⏱ 0s", this);
    timerLabel->setAlignment(Qt::AlignCenter);
    timerLabel->setFixedWidth(84);
    timerLabel->setFixedHeight(40);
    timerLabel->setStyleSheet(
        QString("QLabel { background: %1; border: 1px solid #14b8a6; border-radius: 10px; "
                "font-size: 14px; font-weight: 800; color: #5eead4; padding: 5px 8px; }")
            .arg(gradient("#0f2a30", "#0a1d22")));
    addGlow(timerLabel, QColor(20, 184, 166, 110), 18);

    xrayLabel = new QLabel("", this);
    xrayLabel->setAlignment(Qt::AlignCenter);
    xrayLabel->setFixedHeight(40);
    xrayLabel->setStyleSheet(
        QString("QLabel { background: %1; color: #fde047; border: 1px solid #818cf8; border-radius: 10px; "
                "font-size: 12px; font-weight: 800; padding: 5px 14px; }")
            .arg(gradient("#312e81", "#1e1b4b")));
    addGlow(xrayLabel, QColor(129, 140, 248, 170), 24);
    xrayLabel->hide();

    topPanelLayout->addStretch(1);
    topPanelLayout->addWidget(difficultyComboBox);
    topPanelLayout->addWidget(newGameButton);
    topPanelLayout->addWidget(hintButton);
    topPanelLayout->addWidget(timerLabel);
    topPanelLayout->addWidget(xrayLabel);
    topPanelLayout->addStretch(1);

    mainLayout->addLayout(topPanelLayout);

    gridLayout = new QGridLayout();
    gridLayout->setSpacing(4);
    gridLayout->setContentsMargins(0, 0, 0, 0);

    mainLayout->addStretch(1);
    mainLayout->addLayout(gridLayout, 0);
    mainLayout->setAlignment(gridLayout, Qt::AlignCenter);
    mainLayout->addStretch(1);

    recordsLabel = new QLabel(this);
    recordsLabel->setAlignment(Qt::AlignCenter);
    recordsLabel->setMinimumWidth(420);
    recordsLabel->setStyleSheet(
        QString("QLabel { background: %1; color: #e2e8f0; border: 1px solid #3b3f66; "
                "border-radius: 12px; font-size: 12px; font-weight: 700; padding: 10px 16px; }")
            .arg(gradient("#1a1740", "#12102c")));
    addGlow(recordsLabel, QColor(124, 58, 237, 90), 18);
    mainLayout->addWidget(recordsLabel, 0, Qt::AlignCenter);

    connect(newGameButton, &QPushButton::clicked, this, &MainWindow::onNewGameClicked);
    connect(hintButton, &QPushButton::clicked, this, &MainWindow::onHintClicked);
    connect(difficultyComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onDifficultyChanged);

    uiTimer = new QTimer(this);
    connect(uiTimer, &QTimer::timeout, this, &MainWindow::updateTimer);
    uiTimer->start(500);

    xrayTimer = new QTimer(this);
    xrayTimer->setSingleShot(true);
    connect(xrayTimer, &QTimer::timeout, this, [=]() {
        xrayModeActive = false;
        xrayTempMarks.clear();
        if (xrayLabel) {
            xrayLabel->clear();
            xrayLabel->hide();
        }
        updateUIFromGame();
    });

    onNewGameClicked();
    showMaximized();
}

MainWindow::~MainWindow() {}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    updateCellSizes();
}

void MainWindow::updateCellSizes()
{
    if (buttonMatrix.isEmpty() || buttonMatrix[0].isEmpty()) return;

    int rows = buttonMatrix.size();
    int cols = buttonMatrix[0].size();

    int availW = qMax(200, centralWidget->width() - 80);
    int availH = qMax(200, centralWidget->height() - 290);

    int spacing = gridLayout->spacing();
    int cellByW = (availW - spacing * (cols - 1)) / qMax(1, cols);
    int cellByH = (availH - spacing * (rows - 1)) / qMax(1, rows);

    int cellSize = qBound(18, qMin(cellByW, cellByH), 42);
    int fontSize = qMax(9, static_cast<int>(cellSize * 0.46));

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            QPushButton *btn = buttonMatrix[i][j];
            if (!btn) continue;
            btn->setFixedSize(cellSize, cellSize);
            QFont f = btn->font();
            f.setPixelSize(fontSize);
            f.setBold(true);
            btn->setFont(f);
        }
    }
}

void MainWindow::createBoardUI()
{
    QLayoutItem *item;
    while ((item = gridLayout->takeAt(0)) != nullptr) {
        if (QWidget *widget = item->widget()) {
            widget->disconnect();
            widget->hide();
            delete widget;
        }
        delete item;
    }
    buttonMatrix.clear();

    int rows = session.getGame().getBoard().getRows();
    int cols = session.getGame().getBoard().getCols();
    buttonMatrix.resize(rows, QVector<QPushButton*>(cols));

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            QPushButton *btn = new QPushButton(this);
            btn->setContextMenuPolicy(Qt::CustomContextMenu);
            btn->setCursor(Qt::PointingHandCursor);
            btn->setFocusPolicy(Qt::NoFocus);

            connect(btn, &QPushButton::clicked, this, &MainWindow::handleCellClicked);
            connect(btn, &QPushButton::customContextMenuRequested, this, [=](const QPoint &){
                session.flagCell(i, j);
                updateUIFromGame();
            });

            btn->setProperty("row", i);
            btn->setProperty("col", j);

            gridLayout->addWidget(btn, i, j);
            buttonMatrix[i][j] = btn;
        }
    }

    updateCellSizes();
}

void MainWindow::onNewGameClicked()
{
    xrayModeActive = false;
    xrayTempMarks.clear();
    if (xrayTimer) xrayTimer->stop();
    if (xrayLabel) {
        xrayLabel->clear();
        xrayLabel->hide();
    }

    session.startNewGame(session.getGame().getCurrentDifficulty());
    createBoardUI();
    updateUIFromGame();
}

void MainWindow::onDifficultyChanged(int index)
{
    QTimer::singleShot(0, this, [=]() {
        xrayModeActive = false;
        xrayTempMarks.clear();
        if (xrayTimer) xrayTimer->stop();
        if (xrayLabel) {
            xrayLabel->clear();
            xrayLabel->hide();
        }

        Minesweeper::Difficulty diff;
        if (index == 0) diff = Minesweeper::Difficulty::Easy;
        else if (index == 1) diff = Minesweeper::Difficulty::Medium;
        else diff = Minesweeper::Difficulty::Hard;

        session.startNewGame(diff);
        createBoardUI();
        updateUIFromGame();
    });
}

void MainWindow::handleCellClicked()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    int r = btn->property("row").toInt();
    int c = btn->property("col").toInt();

    if (xrayModeActive && session.getGame().getStatus() == Minesweeper::GameStatus::Playing) {
        const auto &cell = session.getGame().getBoard().getCell(r, c);
        if (!cell.getIsRevealed() && !cell.getIsFlagged()) {
            QString mark = cell.getHasMine() ? "💣" : "✅";
            xrayTempMarks[{r, c}] = mark;
            updateUIFromGame();
        }
        return;
    }

    session.makeMove(r, c);

    updateUIFromGame();

    if (session.getGame().isXrayTriggered() && session.getGame().getStatus() == Minesweeper::GameStatus::Playing) {
        session.clearXrayTriggered();
        xrayModeActive = true;
        xrayTempMarks.clear();
        if (xrayLabel) {
            xrayLabel->setText("⚡ X-Ray Mode: You have 5 seconds — click unopened cells!");
            xrayLabel->show();
        }
        xrayTimer->start(5000);
        return;
    }

    if (session.getGame().getStatus() == Minesweeper::GameStatus::Won) {
        xrayModeActive = false;
        xrayTempMarks.clear();
        if (xrayTimer) xrayTimer->stop();
        if (xrayLabel) {
            xrayLabel->clear();
            xrayLabel->hide();
        }
        QMessageBox::information(this, "Victory!", "Congratulations, You Won! 🎉");
    } else if (session.getGame().getStatus() == Minesweeper::GameStatus::GameOver) {
        xrayModeActive = false;
        xrayTempMarks.clear();
        if (xrayTimer) xrayTimer->stop();
        if (xrayLabel) {
            xrayLabel->clear();
            xrayLabel->hide();
        }
        updateUIFromGame();
        QMessageBox::warning(this, "Game Over", "Boom! You hit a mine. 💥");
    }
}

void MainWindow::onHintClicked()
{
    int r, c;
    if (session.useHint(r, c)) {
        if (r >= 0 && r < buttonMatrix.size() && c >= 0 && c < buttonMatrix[0].size()) {
            buttonMatrix[r][c]->setStyleSheet(
                QString("QPushButton { background: %1; color: #fef08a; font-weight: 900; "
                        "border: 2px solid #fb7185; border-radius: 7px; }")
                    .arg(gradient("#9f1239", "#6b0f2a")));
        }
    }

    hintButton->setText(QString("💡 Hint (%1)").arg(session.getGame().getHintsRemaining()));
}

QString MainWindow::getButtonStyle(bool revealed, bool hasMine, bool flagged, int neighborMines) const
{
    if (flagged) {
        return QString("QPushButton { background: %1; color: #fde047; font-weight: 900; "
                       "border: 1px solid #f59e0b; border-radius: 7px; }"
                       "QPushButton:hover { border-color: #fde68a; }")
            .arg(gradient("#4a3a10", "#2e2409"));
    }
    if (!revealed) {
        return QString("QPushButton { background: %1; border: 1px solid #4b4a8a; border-bottom: 3px solid #2a2860; "
                       "border-radius: 7px; }"
                       "QPushButton:hover { background: %2; border-color: #a78bfa; border-bottom-color: #7c3aed; }"
                       "QPushButton:pressed { border-bottom-width: 1px; background: %3; }")
            .arg(gradient("#3a3878", "#27255a"),
                 gradient("#4d4a9a", "#34317a"),
                 gradient("#27255a", "#27255a"));
    }
    if (hasMine) {
        return QString("QPushButton { background: %1; color: #ffffff; font-weight: 900; "
                       "border: 1px solid #fb7185; border-radius: 7px; }")
            .arg(gradient("#dc2626", "#991b1b"));
    }

    QString color = "#cbd5e1";
    if (neighborMines == 1) color = "#38bdf8";
    else if (neighborMines == 2) color = "#4ade80";
    else if (neighborMines == 3) color = "#fb923c";
    else if (neighborMines == 4) color = "#c084fc";
    else if (neighborMines == 5) color = "#f472b6";
    else if (neighborMines >= 6) color = "#fb7185";

    return QString("QPushButton { background: %1; color: %2; font-weight: 900; "
                   "border: 1px solid #1e2140; border-radius: 7px; }")
        .arg(gradient("#0f1126", "#161938"), color);
}

void MainWindow::updateUIFromGame()
{
    const auto &board = session.getGame().getBoard();
    int rows = board.getRows();
    int cols = board.getCols();

    if (buttonMatrix.size() != rows || (rows > 0 && buttonMatrix[0].size() != cols)) {
        return;
    }

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            const auto &cell = board.getCell(i, j);
            QPushButton *btn = buttonMatrix[i][j];
            if (!btn) continue;

            bool isRevealed = cell.getIsRevealed();
            bool hasMine = cell.getHasMine();
            bool isFlagged = cell.getIsFlagged();
            int neighbors = cell.getNeighborMines();

            if (session.getGame().getStatus() == Minesweeper::GameStatus::GameOver && hasMine) {
                btn->setText("💣");
                btn->setStyleSheet(
                    QString("QPushButton { background: %1; color: #ffffff; border: 1px solid #fb7185; "
                            "border-radius: 7px; }").arg(gradient("#b91c1c", "#7f1d1d")));
                continue;
            }

            if (isFlagged) {
                btn->setText("🚩");
            } else if (isRevealed) {
                if (hasMine) {
                    btn->setText("💣");
                } else if (neighbors > 0) {
                    btn->setText(QString::number(neighbors));
                } else {
                    btn->setText("");
                }
            } else {
                btn->setText("");
            }

            btn->setStyleSheet(getButtonStyle(isRevealed, hasMine, isFlagged, neighbors));

            if (xrayModeActive && !isRevealed && !isFlagged && xrayTempMarks.contains({i, j})) {
                QString mark = xrayTempMarks[{i, j}];
                btn->setText(mark);
                if (mark == "💣") {
                    btn->setStyleSheet(
                        QString("QPushButton { background: %1; color: #fecaca; font-weight: 900; "
                                "border: 2px solid #ef4444; border-radius: 7px; }")
                            .arg(gradient("#5b1a1a", "#3a1010")));
                } else {
                    btn->setStyleSheet(
                        QString("QPushButton { background: %1; color: #a7f3d0; font-weight: 900; "
                                "border: 2px solid #10b981; border-radius: 7px; }")
                            .arg(gradient("#134e3a", "#0b2e23")));
                }
            }
        }
    }

    hintButton->setText(QString("💡 Hint (%1)").arg(session.getGame().getHintsRemaining()));

    if (recordsLabel) {
        const auto &recs = session.getRecords(session.getGame().getCurrentDifficulty());

        if (recs.empty()) {
            recordsLabel->setText("🏆 Top 5 Results — No finished games yet");
        } else {
            QStringList lines;
            lines << "🏆 Top 5 Results";
            for (std::size_t i = 0; i < recs.size(); ++i) {
                const auto &r = recs[i];
                QString diff = "Easy";
                if (r.difficulty == Minesweeper::Difficulty::Medium) diff = "Medium";
                else if (r.difficulty == Minesweeper::Difficulty::Hard) diff = "Hard";

                QString outcome = r.won ? "✅ Win" : "❌ Loss";
                lines << QString("%1. [%2] %3  •  Moves: %4  •  Safe left: %5  •  Time: %6s")
                             .arg(i + 1)
                             .arg(diff)
                             .arg(outcome)
                             .arg(r.moves)
                             .arg(r.remainingSafeCells)
                             .arg(r.timeSeconds);
            }
            recordsLabel->setText(lines.join("\n"));
        }
    }
}

void MainWindow::updateTimer()
{
    timerLabel->setText(QString("⏱ %1s").arg(session.getGame().getElapsedTimeSeconds()));
}

