#include "chatwindow.h"
#include <QTextBrowser>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QMessageBox>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QDebug>
#include <QFont>

ChatWindow::ChatWindow(QWidget *parent)
    : QMainWindow(parent), networkManager(new QNetworkAccessManager(this))
{
    setWindowTitle("月之暗面Kimi聊天机器人");
    resize(900, 1000); // 放大窗口尺寸

    // 设置全局字体
    QFont globalFont = this->font();
    globalFont.setPointSize(12);
    this->setFont(globalFont);

    QWidget *central = new QWidget(this);
    setCentralWidget(central);
    QVBoxLayout *mainLayout = new QVBoxLayout(central);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(20); // 增加布局间距

    // 顶部保存按钮
    QHBoxLayout *topLayout = new QHBoxLayout();
    topLayout->addStretch();
    saveButton = new QPushButton("保存聊天");
    saveButton->setMinimumHeight(40); // 增大按钮高度
    saveButton->setFont(globalFont);
    saveButton->setStyleSheet("QPushButton { border-radius: 5px; padding: 0 15px; }");
    connect(saveButton, &QPushButton::clicked, this, &ChatWindow::onSaveClicked);
    topLayout->addWidget(saveButton);
    mainLayout->addLayout(topLayout);

    // 聊天显示区
    chatBrowser = new QTextBrowser();
    chatBrowser->setOpenExternalLinks(true);
    QFont browserFont = chatBrowser->font();
    browserFont.setPointSize(13); // 聊天区域字体放大
    chatBrowser->setFont(browserFont);
    chatBrowser->setStyleSheet("QTextBrowser { "
                               "background-color: #f5f7fa; "
                               "border: 1px solid #e1e4e8; "
                               "border-radius: 8px; "
                               "padding: 15px; "
                               "}");
    mainLayout->addWidget(chatBrowser, 1);

    // 输入区
    QHBoxLayout *inputLayout = new QHBoxLayout();
    inputEdit = new QLineEdit();
    inputEdit->setPlaceholderText("输入消息，回车发送");
    inputEdit->setMinimumHeight(45); // 增大输入框高度
    inputEdit->setFont(globalFont);
    inputEdit->setStyleSheet("QLineEdit { "
                             "border: 1px solid #e1e4e8; "
                             "border-radius: 8px; "
                             "padding: 0 15px; "
                             "}");

    sendButton = new QPushButton("发送");
    sendButton->setMinimumHeight(45); // 增大发送按钮高度
    sendButton->setMinimumWidth(100); // 增大发送按钮宽度
    sendButton->setFont(globalFont);
    sendButton->setStyleSheet("QPushButton { "
                              "background-color: #007bff; "
                              "color: white; "
                              "border: none; "
                              "border-radius: 8px; "
                              "padding: 0 15px; "
                              "}"
                              "QPushButton:hover { "
                              "background-color: #0069d9; "
                              "}");

    inputLayout->addWidget(inputEdit, 1);
    inputLayout->addSpacing(15);
    inputLayout->addWidget(sendButton);
    mainLayout->addLayout(inputLayout);

    connect(sendButton, &QPushButton::clicked, this, &ChatWindow::onSendClicked);
    connect(inputEdit, &QLineEdit::returnPressed, this, &ChatWindow::onSendClicked);
    connect(networkManager, &QNetworkAccessManager::finished,
            this, &ChatWindow::onReplyFinished);

    chatBrowser->append("<span style='color:gray;'>系统: Kimi API 准备就绪，请输入消息开始对话！</span>");
}

/* ---------- 发送按钮 ---------- */
void ChatWindow::onSendClicked()
{
    QString userMsg = inputEdit->text().trimmed();
    if (userMsg.isEmpty()) return;

    QString time = QDateTime::currentDateTime().toString("HH:mm:ss");
    chatBrowser->append(QString("<b style='color:#28a745;'>我 %1</b><br>%2").arg(time, userMsg));
    inputEdit->clear();

    sendChatRequest(userMsg);
}

/* ---------- Kimi 对话接口 ---------- */
void ChatWindow::sendChatRequest(const QString &userMsg)
{
    // Kimi API接口地址
    QUrl url("https://api.moonshot.cn/v1/chat/completions");
    QNetworkRequest req(url);

    // 设置请求头
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    req.setRawHeader("Authorization", QString("Bearer %1").arg(m_apiKey).toUtf8());

    // 构建请求体
    QJsonObject json;
    json["model"] = "moonshot-v1-8k";  // Kimi模型名称
    json["temperature"] = 0.7;

    // 消息列表
    QJsonArray messages;
    messages.append(QJsonObject{{"role", "user"}, {"content", userMsg}});
    json["messages"] = messages;

    QByteArray body = QJsonDocument(json).toJson();

    // 发送POST请求
    QNetworkReply *reply = networkManager->post(req, body);
    Q_UNUSED(reply)

    qDebug() << "发送请求: " << body;
}

/* ---------- 接收回复 ---------- */
void ChatWindow::onReplyFinished(QNetworkReply *reply)
{
    qDebug() << "HTTP状态码: " << reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();

    if (reply->error() != QNetworkReply::NoError) {
        chatBrowser->append(QString("<span style='color:red;'>网络错误: %1</span>").arg(reply->errorString()));
        reply->deleteLater();
        return;
    }

    QByteArray data = reply->readAll();
    QJsonObject obj = QJsonDocument::fromJson(data).object();
    QString botText;

    // 解析Kimi API响应
    if (obj.contains("choices") && obj["choices"].isArray()) {
        QJsonArray choices = obj["choices"].toArray();
        if (!choices.isEmpty()) {
            QJsonObject choice = choices[0].toObject();
            if (choice.contains("message") && choice["message"].isObject()) {
                QJsonObject message = choice["message"].toObject();
                botText = message["content"].toString();
            } else {
                botText = "响应格式错误: 未找到message字段";
            }
        } else {
            botText = "响应格式错误: choices数组为空";
        }
    } else if (obj.contains("error")) {
        QJsonObject error = obj["error"].toObject();
        botText = QString("API错误: %1").arg(error["message"].toString());
    } else {
        botText = "解析失败: " + QString(data);
    }

    qDebug() << "原始响应: " << data;

    QString time = QDateTime::currentDateTime().toString("HH:mm:ss");
    chatBrowser->append(QString("<b style='color:#007bff;'>Kimi %1</b><br>%2").arg(time, botText));
    chatBrowser->moveCursor(QTextCursor::End);
    reply->deleteLater();
}

/* ---------- 保存聊天记录 ---------- */
void ChatWindow::onSaveClicked()
{
    QString content = chatBrowser->toHtml();
    if (content.isEmpty()) return;

    QString defaultName = "chat_" + QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss") + ".html";
    QString path = QFileDialog::getSaveFileName(this, "保存聊天记录", defaultName, "HTML (*.html)");
    if (path.isEmpty()) return;

    QFile file(path);
    // 以UTF-8编码写入，解决乱码问题
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        out.setCodec("UTF-8"); // 明确设置编码格式
        // 生成完整的HTML文档结构
        out << "<!DOCTYPE html>\n"
            << "<html>\n"
            << "<head>\n"
            << "<meta charset='utf-8'>\n"
            << "<title>聊天记录 " << QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss") << "</title>\n"
            << "<style>\n"
            << "body { font-family: SimHei, Microsoft YaHei, sans-serif; line-height: 1.6; padding: 20px; }\n"
            << "b { margin-right: 10px; }\n"
            << "</style>\n"
            << "</head>\n"
            << "<body>\n"
            << content
            << "\n</body>\n"
            << "</html>";
        file.close();
        QMessageBox::information(this, "保存成功", "已保存到 " + path);
    } else {
        QMessageBox::warning(this, "保存失败", "无法写入文件: " + file.errorString());
    }
}
