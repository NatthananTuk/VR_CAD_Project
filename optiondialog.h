#ifndef OPTIONDIALOG_H
#define OPTIONDIALOG_H

/** @file optiondialog.h
* This file contains the declaration of all exported function in optiondialog
*/

#include <QDialog>
/*provide dialog window*/
#include <QSpinBox>
/*provide a spin box widget*/
#include <QLineEdit>
/*A line edit allows users to enter and edit a single line of plain text with useful editing functions*/
#include <QCheckBox>
/*provides a checkbox with a text label*/
#include <qcolordialog>
/*provides a dialog widget for specifying colors*/

namespace Ui {
class OptionDialog;
}

class OptionDialog : public QDialog
{
    Q_OBJECT

public:
    explicit OptionDialog(QWidget *parent = nullptr);
    ~OptionDialog();
    QString getText();

public slots:

    int redEdit();
    int greenEdit();
    int blueEdit();
    bool visibletick();
    /** setter function to set the name
    * param text
    */
    void setName(const QString& text);
    /** setter function to set the rgb color
    * param r, g, b
    */
    void setrgbcolor(const int& r, const int& g, const int& b);
    /** setter function to set the visible
    * param text
    */
    void setVisible(const QString& text);
    /** setter function to set the color( color dialog) */
    void setColorDialog();
private:
    Ui::OptionDialog *ui;
};


#endif // OPTIONDIALOG_H
