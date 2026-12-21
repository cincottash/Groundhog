// The edge of the left column of cards, dragged to make the column wider or narrower (as in yt-arch and Biblioglot,
// the user, 2026-12-20: "the same way we do in the most recent build of the YT Arch project"). A strip with the
// resize pointer, drawn as nothing, in the gap right of the panel, above its neighbours.
//
// While it is dragged, `moving` gets the width asked for (at most about 60 times a second, the newest one); on
// release, `done`. A double-click asks for the usual width (`reset`); a right-click shows Reset Panel Width.
#pragma once

#include <QElapsedTimer>
#include <QTimer>
#include <QWidget>

#include <functional>

class QMenu;

class PanelEdge : public QWidget {
public:
    // width: how wide the strip is; inset: how far it reaches into the panel (0: all of it beside the panel).
    PanelEdge(QWidget* panel, int width, int inset, const char* testId);
    void place();
    QWidget* panel() const { return m_panel; }
    QMenu* menu();   // the right-click menu (the tests read it without opening it)

    std::function<void(int)> moving, done;
    std::function<void()> reset;

protected:
    bool eventFilter(QObject* o, QEvent* e) override;
    void mousePressEvent(QMouseEvent* e) override;
    void mouseMoveEvent(QMouseEvent* e) override;
    void mouseReleaseEvent(QMouseEvent* e) override;
    void mouseDoubleClickEvent(QMouseEvent* e) override;
    void contextMenuEvent(QContextMenuEvent* e) override;

private:
    int widthAt(qreal x) const { return m_startWidth + int(x - m_startX); }
    void sendPending();

    QWidget* m_panel;
    int m_width;
    int m_inset;
    qreal m_startX = 0;
    int m_startWidth = 0;
    bool m_dragging = false;
    int m_pending = -1;
    QElapsedTimer m_sinceSent;
    QTimer m_moveTimer;
};
