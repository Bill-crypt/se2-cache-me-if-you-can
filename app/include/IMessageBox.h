#pragma once

#include <QMessageBox>

class IMessageBox {
public:
    virtual ~IMessageBox() = default;
    virtual void showEmergencyDialog(const QString& message) = 0;
};

// productive implementation
class QtMessageBox : public IMessageBox {
public:
    void showEmergencyDialog(const QString& message) override {
        QMessageBox msgBox;
        msgBox.setWindowTitle("EMERGENCY STOP");
        msgBox.setText(message);
        msgBox.setIcon(QMessageBox::Critical);
        msgBox.setStandardButtons(QMessageBox::Ok);
        msgBox.exec();
    }
};

// moc for tests
class MockMessageBox : public IMessageBox {
public:
    mutable QString lastMessage_;
    mutable int callCount_ = 0;

    void showEmergencyDialog(const QString& message) override {
        lastMessage_ = message;
        callCount_++;
    }

    QString getLastMessage() const { return lastMessage_; }
    int getCallCount() const { return callCount_; }
    void reset() { lastMessage_.clear(); callCount_ = 0; }
};
