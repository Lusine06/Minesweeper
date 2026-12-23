#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QTimer>
#include <QVector>
#include <QMap>
#include <QPair>
#include <QString>
#include <QResizeEvent>
#include "GameSession.hpp"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void onNewGameClicked();
    void onDifficultyChanged(int index);
    void handleCellClicked();
    void onHintClicked();
    void updateTimer();

private:
    void createBoardUI();
    void updateUIFromGame();
    void updateCellSizes();
    QString getButtonStyle(bool revealed, bool hasMine, bool flagged, int neighborMines) const;

    QWidget *centralWidget = nullptr;
    QVBoxLayout *mainLayout = nullptr;
    QHBoxLayout *topPanelLayout = nullptr;
    QGridLayout *gridLayout = nullptr;

    QComboBox *difficultyComboBox = nullptr;
    QPushButton *newGameButton = nullptr;
    QPushButton *hintButton = nullptr;
    QLabel *timerLabel = nullptr;
    QLabel *xrayLabel = nullptr;
    QLabel *recordsLabel = nullptr;
    QTimer *uiTimer = nullptr;
    QTimer *xrayTimer = nullptr;

    bool xrayModeActive = false;
    QMap<QPair<int, int>, QString> xrayTempMarks;

    QVector<QVector<QPushButton*>> buttonMatrix;
    Minesweeper::GameSession session;
};

#endif
