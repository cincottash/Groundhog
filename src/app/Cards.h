// The window's cards, exactly as yt-arch's (the user, 2026-12-20: "I want all the cards to have the exact same
// behavior with the same locking mechanism, the same translucency, the same way they rearrange themselves and resize
// themselves"): made with a title, a padlock and a Hide/Show link, dragged to another place in their column or into
// the other one (CardMover), with the folds, the order, each card's column and its lock kept in the settings. The
// left column's width follows a drag on its edge (PanelEdge). Open cards named "tall" share the spare height.
//
// A card's name (its title in English, "PLAYBACK") is what the settings and the code use; it shows translated.
#pragma once

#include "Settings.h"

#include <QHash>
#include <QObject>
#include <QStringList>

class QAbstractButton;
class QFrame;
class QLabel;
class QToolButton;
class QVBoxLayout;
class QWidget;
class CardMover;
class PanelEdge;

class Cards : public QObject {
    Q_OBJECT
public:
    explicit Cards(Settings& s, QObject* parent);
    QFrame* make(const QString& title, QVBoxLayout** body);
    void setOpen(const QString& title, bool open, bool save = true);
    bool isOpen(const QString& title) const;
    bool has(const QString& title) const { return m_cards.contains(title); }
    QStringList titles() const { return m_cards.keys(); }

    // After the cards are in their columns (each column: cards, then one stretch). tall: the cards that take the
    // spare height while open (the first four parts of it, each other one part), in whichever column they are.
    // leftArea: the left column's scroll area, whose width is dragged. The orders are kept in the settings.
    void setup(QVBoxLayout* left, QWidget* leftWidget, QWidget* leftArea, const QStringList& leftTitles,
               QVBoxLayout* right, QWidget* rightWidget, const QStringList& rightTitles, const QStringList& tall);
    void setLocked(bool locked);                                   // Lock Cards: every card
    void setCardLocked(const QString& title, bool locked, bool save = true);   // its padlock: this card alone
    bool isCardLocked(const QString& title) const;                 // its own lock (not Lock Cards)
    void resetView();                                              // folds, locks, columns, the left column's width

    CardMover* mover() const { return m_mover; }
    PanelEdge* leftEdge() const { return m_edge; }
    QAbstractButton* lockButton(const QString& title) const { return m_cards.value(title).lock; }
    QFrame* frame(const QString& title) const { return m_cards.value(title).frame; }
    // The left column's usual width (what its cards need, in this language): double-click on its edge goes back to it
    void setUsualLeftWidth(int px);
    int usualLeftWidth() const { return m_usual; }
    int leftWidth() const;
    void setLeftWidth(int px, bool save);                          // kept (save) or only shown while dragging

signals:
    void changed();                 // something to save
    void toggled(const QString& title, bool open);

private:
    struct Card {
        QFrame* frame = nullptr;
        QWidget* body = nullptr;
        QToolButton* toggle = nullptr;
        QWidget* head = nullptr;
        QAbstractButton* lock = nullptr;
    };
    void updateStretch();
    void updateLock(const QString& title);
    int clampLeft(int px) const;

    Settings& m_s;
    QHash<QString, Card> m_cards;
    CardMover* m_mover = nullptr;
    PanelEdge* m_edge = nullptr;
    QVBoxLayout* m_left = nullptr;
    QVBoxLayout* m_right = nullptr;
    QWidget* m_leftWidget = nullptr;
    QWidget* m_leftArea = nullptr;
    QWidget* m_rightWidget = nullptr;
    QStringList m_tall;
    int m_usual = 360;
};
