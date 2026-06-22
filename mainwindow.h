#ifndef MAINWINDOW_H
#define MAINWINDOW_H


/** @file mainwindow.h
* This file contains the declaration of all exported function in mainwindow
*/

#include <QMainWindow>
/**
 * @brief The QMainWindow class provides a main application window.
 */

#include <QFileDialog>
/**
 * @brief The QFileDialog class provides a dialog that allows users to select files or directories.
 */

#include <vtkSmartPointer.h>
/**
 * @brief A smart pointer class for VTK objects.
 */

#include <vtkPlane.h>
/**
 * @brief A geometric representation of a plane in 3D space.
 */

#include <vtkClipDataSet.h>
/**
 * @brief Clips an input dataset with user-specified implicit function or scalar data.
 */

#include <vtkShrinkFilter.h>
/**
 * @brief Reduces the size of an input dataset by a specified factor.
 */

#include <VtkCylinderSource.h>
/**
 * @brief Generates polygonal data representing a cylinder.
 */

#include <VtkPolyDataMapper.h>
/**
 * @brief Maps polygonal data (vtkPolyData) to graphics primitives.
 */

#include <vtkDataSetMapper.h>
/**
 * @brief Maps dataset (vtkDataSet) to graphics primitives.
 */

#include <vtkRenderer.h>
/**
 * @brief Renders geometric and image data onto a viewport.
 */

#include <vtkGenericOpenGLRenderWindow.h>
/**
 * @brief A platform-independent render window, provides a skeleton for implementing a render window using one's own OpenGL context and drawable.
 */

#include "optiondialog.h"
/**
 * @brief Include optiondialog header file.
 */

#include "ModelPartList.h"
/**
 * @brief Include ModelPartList header files.
 */

#include "ModelPart.h"
/**
 * @brief Include ModelPart header file.
 */

#include "VRRenderThread.h"
/**
 * @brief Include VRRenderThread header file.
 */


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
    
signals:
    /**This function handle the function that update status message
    * @parem timeout is the parameter**/
    void statusUpdateMessage(const QString& message, int timeout);
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    /**This function handle update the rendering of the screens**/
    void updateRender();
    /**This function handle update the rendering of the screen
    * @param index is the parameter
    * @return updateRender from tree
    **/
    void updateRenderFromTree(const QModelIndex& indexs);
    /*This function handle update color and visible of the model part
    * @param *parent, red,green,blue,visible are parameter
    */
    void updateChildren(ModelPart* parent, int red, int green, int blue, bool isVisible);
    void updateVRRenderFromTree(const QModelIndex& index);
    void applyFilters();
    void applyPartFilters();
    //void applyVRFilters();
	
//Example of slot definition in mainwindow.h---------------------------
//Add this to the MainWindow class definition
public slots:
    /*This function handle the function of clicking item in the tree view*/
    void handleTreeClicked();
    /*This function handle when changing background color*/
    void backgroundColorDialog();
    /*This function handle to resetting the model view when upload the model part*/
    void resetCam();
//------------------------------------------------------------------------
private slots:
    /*This function handles the action when click open the files*/
    void on_actionOpen_File_triggered();
    /*This function handles the action triggered when selected "item option" from menu*/
    void on_actionItem_Options_triggered();
    /*This function handles the action to delete the model part when selected "delete" from menu*/
    void on_actionDelete_triggered();
    /*This function handles the light intensity slider that use to control the light intensity
    * @param value is the parameter*/
    void on_horizontalSlider_1_valueChanged(int value);

    void on_actionStart_VR_triggered();

    void on_checkBox_stateChanged(int arg1);

    void on_checkBox_2_stateChanged(int arg1);

private:
	Ui::MainWindow *ui;                                                        /**< Pointer to the UI object of the main window. */

	ModelPartList* partList;                                                   /**< Pointer to ModelPartList for managing model parts in the tree view. */

	vtkSmartPointer<vtkRenderer> renderer;                                     /**< Smart pointer to vtkRenderer, used to render actors on the screen. */

	vtkSmartPointer<vtkGenericOpenGLRenderWindow> renderWindow;                /**< Smart pointer to vtkGenericOpenGLRenderWindow, the render window for 3D rendering. */

	vtkSmartPointer<vtkLight> light;                                            /**< Smart pointer to vtkLight, used to control lighting in 3D scenes. */

	ModelPart* selectedPart;                                                    /**< Pointer to the selected model part. */

	bool isClippingApplied;                                                     /**< Flag indicating whether clipping is applied to the selected part. */

	bool isShrinkingApplied;                                                    /**< Flag indicating whether shrinking is applied to the selected part. */

	vtkNew<vtkCylinderSource> cylinder;                                         /**< Instance of vtkCylinderSource to generate polygonal data representing a cylinder. */

	vtkNew<vtkDataSetMapper> cylinderMapper;                                     /**< Instance of vtkDataSetMapper to map dataset to graphics primitives for the cylinder. */

	vtkNew<vtkActor> cylinderActor;                                             /**< Instance of vtkActor representing the cylinder in the scene. */

	VRRenderThread* vrThread;                                                    /**< Pointer to the VRRenderThread object responsible for VR rendering. */

};
#endif // MAINWINDOW_H
