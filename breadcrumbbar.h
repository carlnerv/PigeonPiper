#ifndef BREADCRUMBBAR_H
#define BREADCRUMBBAR_H

#include <QWidget>
#include <QHBoxLayout>
#include <QPushButton>
#include <QList>
#include <QStringList>
#include <QMenu>

class BreadcrumbBar : public QWidget {
    Q_OBJECT
public:
    explicit BreadcrumbBar(QWidget *parent = nullptr);
    void setPath(const QString &rootLabel, const QString &subPath);

signals:
    void pathClicked(const QString &targetPath);

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    void updateLayout();

    QHBoxLayout *m_layout;
    QPushButton *m_ellipsisBtn;
    QList<QPushButton*> m_buttons;
    QMenu *m_ellipsisMenu;
};

#endif // BREADCRUMBBAR_H