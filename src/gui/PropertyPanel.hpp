#pragma once
#include "../models/GraphicObject.hpp"
#include <QDockWidget>
#include <QFormLayout>
#include <QDoubleSpinBox>

class PropertyPanel : public QDockWidget
{
    Q_OBJECT
    private:
    GraphicObject* currentSelectedObject = nullptr;
    QFormLayout *layout;
    double maxWidth;
    double maxHeight;

    public:
    PropertyPanel(QWidget *parent = nullptr);
    ~PropertyPanel();
    void setMaxDimensions(double width, double height);
    void setObject(GraphicObject* object);
    void clear();
    void clearForm();
    QDoubleSpinBox* createDoubleSpinBox(double value, double step, double min, double max, int decimals, std::function<void(double)> onCommit);

    signals:
    void objectModified(std::function<void()> oldState, std::function<void()> newState, std::string description);
};
