#include "breadcrumbbar.h"
#include <QResizeEvent>
#include <QStyle>

BreadcrumbBar::BreadcrumbBar(QWidget *parent) : QWidget(parent) {
    m_layout = new QHBoxLayout(this);
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(0); // 0间距设计

    m_ellipsisBtn = new QPushButton("...");
    m_ellipsisBtn->setFlat(true);
    m_ellipsisBtn->hide();
    
    // 省略号按钮样式（带左圆角）
    QString style = "QPushButton {"
                    "  background-color: #f8f9fa;"
                    "  border: 1px solid #dee2e6;"
                    "  border-right: none;"
                    "  border-top-left-radius: 4px;"
                    "  border-bottom-left-radius: 4px;"
                    "  padding: 4px 10px;"
                    "  font-weight: bold;"
                    "  min-height: 24px;"
                    "}"
                    "QPushButton:hover { background-color: #e9ecef; }";
    m_ellipsisBtn->setStyleSheet(style);
    
    m_ellipsisMenu = new QMenu(this);
    m_ellipsisBtn->setMenu(m_ellipsisMenu); // 绑定下拉菜单
    
    m_layout->addWidget(m_ellipsisBtn);
    m_layout->addStretch(); // 弹簧把按钮往左推
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
}

void BreadcrumbBar::setPath(const QString &rootLabel, const QString &subPath) {
    // 1. 清理旧按钮
    for (QPushButton *btn : m_buttons) {
        m_layout->removeWidget(btn);
        btn->deleteLater();
    }
    m_buttons.clear();

    QStringList parts = subPath.split('/', QString::SkipEmptyParts);
    
    // 2. 循环创建新按钮
    for (int i = -1; i < parts.size(); ++i) {
        QString btnText = (i == -1) ? rootLabel : parts[i];
        QPushButton *btn = new QPushButton(btnText);
        
        if (i == -1) {
            btn->setIcon(style()->standardIcon(QStyle::SP_ComputerIcon));
        }

        QString style= "QPushButton {"
                       "  background-color: #f8f9fa;"
                       "  border: 1px solid #dee2e6;"
                       "  border-right: none;"
                       "  border-radius: 0px;"
                       "  padding: 4px 12px;"
                       "  font-size: 14px;"
                       "  min-height: 24px;"
                       "}"
                       "QPushButton:hover { background-color: #e9ecef; }"
                       "QPushButton:pressed { background-color: #dee2e6; }";
                        
        if (i == -1) style += "QPushButton { border-top-left-radius: 4px; border-bottom-left-radius: 4px; }";
        if (i == parts.size() - 1) style += "QPushButton { font-weight: bold; border-right: 1px solid #dee2e6; border-top-right-radius: 4px; border-bottom-right-radius: 4px; }";
        
        btn->setStyleSheet(style);

        QString targetPath = "";
        if (i >= 0) targetPath = "/" + parts.mid(0, i + 1).join("/");
        btn->setProperty("targetPath", targetPath);

        connect(btn, &QPushButton::clicked, this, [this, btn]() {
            emit pathClicked(btn->property("targetPath").toString());
        });

        m_layout->insertWidget(m_layout->count() - 1, btn);
        m_buttons.append(btn);
    }
    updateLayout(); // 触发折叠计算
}

void BreadcrumbBar::resizeEvent(QResizeEvent *event) {
    QWidget::resizeEvent(event);
    updateLayout();
}

void BreadcrumbBar::updateLayout() {
    if (m_buttons.isEmpty()) return;

    int availableWidth = this->width();
    int usedWidth = m_ellipsisBtn->sizeHint().width() + m_layout->spacing(); 
    bool needEllipsis = false;

    // 从右向左计算可用空间
    for (int i = m_buttons.size() - 1; i >= 0; --i) {
        QPushButton *btn = m_buttons[i];
        int btnWidth = btn->sizeHint().width() + m_layout->spacing();

        if (usedWidth + btnWidth > availableWidth && i != m_buttons.size() - 1) {
            btn->hide();
            needEllipsis = true;
        } else {
            btn->show();
            usedWidth += btnWidth;
        }
    }

    m_ellipsisBtn->setVisible(needEllipsis);
    
    // 更新下拉菜单中的隐藏项
    m_ellipsisMenu->clear();
    if (needEllipsis) {
        for (int i = 0; i < m_buttons.size(); ++i) {
            if (m_buttons[i]->isHidden()) {
                QAction *act = m_ellipsisMenu->addAction(m_buttons[i]->text());
                QString targetPath = m_buttons[i]->property("targetPath").toString();
                connect(act, &QAction::triggered, this, [this, targetPath]() {
                    emit pathClicked(targetPath);
                });
            }
        }
    }
}