/** @file optiondialog.cpp
* This file contains the function that us in optiondialog
* contain all option UI
*/

#include "optiondialog.h"
/*Include optiondialog header file*/
#include "ui_optiondialog.h"
/*Include optiondialog ui*/

/**OptionDialog  constructor
* intialize UI
*connect UI to each slot*/
OptionDialog::OptionDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::OptionDialog)
{
    ui->setupUi(this);
    //RGB,visible
    connect(ui->RED, &QSpinBox::valueChanged, this, &OptionDialog::redEdit);
    connect(ui->GREEN, &QSpinBox::valueChanged, this, &OptionDialog::greenEdit);
    connect(ui->BLUE, &QSpinBox::valueChanged, this, &OptionDialog::blueEdit);
    connect(ui->visible, &QAbstractButton::toggled, this, &OptionDialog::visibletick);
    connect(ui->pushButton, &QPushButton::released, this, &OptionDialog::setColorDialog);
}

/**OptionDialog Destructor*/
OptionDialog::~OptionDialog()
{
    delete ui;
}

/**Return text display in the "Text" line edit
* @return Text
*/
QString OptionDialog::getText() {
    return ui->Text->displayText();
}

/**Return current red value in the red spin box
* @return The RED value show in the red spin box
*/
int OptionDialog::redEdit() {
    return ui->RED->value();
}

/**Return current green value in the green spin box
* @return The GREEN value show in the green spin box
*/
int OptionDialog::greenEdit() {
    return ui->GREEN->value();
}

/**Return current blue value in the blue spin box
* @return The BLUE value show in the blue spin box
*/
int OptionDialog::blueEdit() {
    return ui->BLUE->value();
}

/* @return show trick in visible check box*/
bool OptionDialog::visibletick() {
    return ui->visible->isChecked();
}

/** setter function to set the name
* @param text
*/
void OptionDialog::setName(const QString& text) {
    ui->Text->setText(text);
}

/** Set the rgb value of the rgb spin boxes
* @param r set in red spin box
* @param g set in green spin box
* @param b set in blue spin box
*/
void OptionDialog::setrgbcolor(const int& r, const int& g, const int& b) {
    ui->RED->setValue(r);
    ui->GREEN->setValue(g);
    ui->BLUE->setValue(b);
}

/**Set the check state of visible checkbox
* @param text(string "TRUE" , "FALSE")
*/
void OptionDialog::setVisible(const QString& text) {
    if (text == "true") {
        ui->visible->setChecked(true);
    }
    else {
        ui->visible->setChecked(false);
    }
}

/** function to use color dialog , call up when click color*/
void OptionDialog::setColorDialog() {
    QColor color = QColorDialog::getColor(Qt::white, this, "Color");
    if (color.isValid()) {
        ui->RED->setValue(color.red());
        ui->GREEN->setValue(color.green());
        ui->BLUE->setValue(color.blue());
    }
}