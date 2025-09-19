#pragma once
#include <QMainWindow>
#include <QNetworkAccessManager>

QT_BEGIN_NAMESPACE
class QTextBrowser;
class QLineEdit;
class QPushButton;
QT_END_NAMESPACE

class ChatWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit ChatWindow(QWidget *parent = nullptr);

private slots:
    void onSendClicked();
    void onReplyFinished(QNetworkReply *reply);
    void onSaveClicked();

private:
    void sendChatRequest(const QString &userMsg);

    QTextBrowser *chatBrowser;
    QLineEdit   *inputEdit;
    QPushButton *sendButton;
    QPushButton *saveButton;
    QNetworkAccessManager *networkManager;

    // Kimi API密钥
    QString m_apiKey = "sk-1rA2BpkUvNT0UdNFrGBHRaQIYtQQrrT6gbwhFW5ZiOXPsczy";  // <<<< 替换为你的Kimi API Key
};
