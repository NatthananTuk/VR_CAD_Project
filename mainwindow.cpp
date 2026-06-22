/** @file mainwindow.cpp
* This file declares the mainwindow class
*/

#include "mainwindow.h"
/*Include mainwindow header file*/
#include "./ui_mainwindow.h"
/*Include mainwindow ui*/
#include <QMessageBox>
/*A message box displays a primary text to alert the user to a situation*/
#include <QFileDialog>
/*The QFileDialog class provides a dialog that allows users to select files or directories*/
#include <QLineEdit>
/*A line edit allows users to enter and edit a single line of plain text with useful editing functions*/

/*installed the VTK library
* pointer, set data mapper, STL file reader, poly data mapper, create actor, set property, render screen, camera
 */
#include "vtkLight.h"
#include <vtkSmartPointer.h>
#include <vtkPlane.h>
#include <vtkClipDataSet.h>
#include <vtkShrinkFilter.h>
#include <VtkCylinderSource.h>
#include <VtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkProperty.h>
#include <vtkCamera.h>
#include "VRRenderThread.h"





 /**
  * @brief Constructor for the MainWindow class.
  *
  * Initializes the MainWindow object with the given parent and sets up the user interface.
  *
  * @param parent Pointer to the parent widget.
  */
MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow), vrThread(nullptr)
{
    /** constructor for mainwindow class
    * iniatalize UI*/
    ui->setupUi(this);

    this->setWindowTitle("VR Simulation");
    this->setWindowIcon(QIcon(":/Icons/vr.png"));


    /**Connect and link button in the UI**/
    connect(this, &MainWindow::statusUpdateMessage, ui->statusbar, &QStatusBar::showMessage);

    connect(ui->treeView, &QTreeView::clicked, this, &MainWindow::handleTreeClicked);
    ui->treeView->addAction(ui->actionItem_Options);
    ui->treeView->addAction(ui->actionDelete);
    connect(ui->pushButton_2, &QPushButton::released, this, &MainWindow::backgroundColorDialog);


    connect(ui->checkBox, &QCheckBox::stateChanged, this, &MainWindow::on_checkBox_stateChanged);
    connect(ui->checkBox_2, &QCheckBox::stateChanged, this, &MainWindow::on_checkBox_2_stateChanged);

    this->partList = new ModelPartList("PartsList");

    ui->treeView->setModel(this->partList);


    ui->label_Slider_1_Value->setText(QString::number(ui->horizontalSlider_1->value()));



    /*Link a render window with QT widget*/
    renderWindow = vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();
    ui->vtkWidget->setRenderWindow(renderWindow);

    /*Add renderer*/
    renderer = vtkSmartPointer<vtkRenderer>::New();
    renderWindow->AddRenderer(renderer);

    cylinder->SetResolution(8);

    //vtkNew<vtkPolyDataMapper>cylinderMapper;
    isClippingApplied = 0;
    isShrinkingApplied = 0;
    cylinderMapper->SetInputConnection(cylinder->GetOutputPort());


    selectedPart = nullptr;

    cylinderActor->SetMapper(cylinderMapper);
    cylinderActor->GetProperty()->SetColor(1., 0., 0.35);
    cylinderActor->RotateX(30.0);
    cylinderActor->RotateY(-45.0);

    renderer->AddActor(cylinderActor);


    renderer->ResetCamera();
    renderer->GetActiveCamera()->Azimuth(30);
    renderer->GetActiveCamera()->Elevation(30);
    renderer->ResetCameraClippingRange();
    renderer->GetRenderWindow()->Render();

    
    /**Manually create multiple level in the tree view*/
    ModelPart* rootItem = this->partList->getRootItem();

    for (int i = 0; i < 3; i++) {
        QString name = QString("TopLevel %1").arg(i);
        QString visible("true");

        ModelPart* children = new ModelPart({ name, visible });

        rootItem->appendChild(children);
    }
}

/**
 * @brief Destructor for the MainWindow class.
 *
 * Cleans up resources and deallocates memory.
 */
MainWindow::~MainWindow()
{
    delete ui;
    /**Mainwindow Destructor**/
}

/**
 * @brief Handle the click event on the tree view.
 *
 * This function shows what item is selected in the tree view and updates the status message accordingly.
 */
void MainWindow::handleTreeClicked() {
    /** Show what you are selecting in tree view
    * Update status massage when clicked*/
    qDebug() << "Tree clicked";

    QModelIndex index = ui->treeView->currentIndex();

    selectedPart = static_cast<ModelPart*>(index.internalPointer());

    QString text = selectedPart->data(0).toString();

    emit statusUpdateMessage(QString("The selected item is: ") + text, 0);
}

/**
 * @brief Open a color dialog to change the background color.
 *
 * This function allows the user to select a color using a color dialog and changes the background color of the renderer accordingly.
 */
void MainWindow::backgroundColorDialog()
{
    /**Change the background color using color dialog*/
    QColor color = QColorDialog::getColor(Qt::white, this, "Background Color Selected : ");
    if (color.isValid()) {
        std::cout << "before setting color\n";
        double redbackground = color.red();
        double greenbackground = color.green();
        double bluebackground = color.blue();
        renderer->SetBackground(redbackground / 255.0, greenbackground / 255.0, bluebackground / 255.0);
        renderer->GetRenderWindow()->Render();
        std::cout << "after ui color\n";

        if (this->vrThread != nullptr) {
            vrThread->issueCommand(VRRenderThread::CHANGE_COLOR, redbackground/ 255.0 , greenbackground / 255.0, bluebackground / 255.0);
        }
        std::cout << "after renderthread color\n";

    }
}


/**
 * @brief Handle the action triggered to open a file.
 *
 * This function opens an STL file, creates a new ModelPart, loads file data, creates a new actor, adds the actor to the renderer,
 * and updates the tree view and status message accordingly.
 */
void MainWindow::on_actionOpen_File_triggered()
{
    /**Open STL file and create a new ModelPart
    * load file data
    * create new actor
    * add actor to renderer
    * update tree view and massage
    */
    updateRender();
    QModelIndex index = ui->treeView->currentIndex();
    selectedPart = static_cast<ModelPart*>(index.internalPointer());
    QString text = selectedPart->data(0).toString();
    QStringList fileNames = QFileDialog::getOpenFileNames(this, tr("Open File"), "C:\\", tr("STL Files(*.stl);;Text Files(*.txt)"));
    for (const QString& fileName : fileNames) {
        ModelPart* part = new ModelPart({ fileName, QString("true") });
        selectedPart->appendChild(part);
        part->loadSTL(fileName);
        vtkSmartPointer<vtkActor> childActor = part->getActor();
        renderer->AddActor(childActor);
        emit statusUpdateMessage(QString("Open File action triggered: ") + fileName, 0);
    }
    light = vtkSmartPointer<vtkLight>::New();
    renderer->AddLight(light);
    light->SetIntensity(0.5);
    resetCam();
    
    renderer->ResetCamera();
    renderer->GetActiveCamera()->Azimuth(30);
    renderer->GetActiveCamera()->Elevation(30);
    renderer->ResetCameraClippingRange();
    renderer->GetRenderWindow()->Render();
}

/**
 * @brief Handle the action triggered to set the options of a model part.
 *
 * This function sets the color and visibility of each model part and updates the status message accordingly.
 */
void MainWindow::on_actionItem_Options_triggered(){
    /** Set the color of each model part*/
    QModelIndex index = ui->treeView->currentIndex();
    selectedPart = static_cast<ModelPart*>(index.internalPointer());
    QString text = selectedPart->data(0).toString();
    QString visibility = selectedPart->data(1).toString();
    int redVal = selectedPart->getColourR();
    int greenVal = selectedPart->getColourG();
    int blueVal = selectedPart->getColourB();

    OptionDialog dialog(this);

    dialog.setName(text);
    dialog.setVisible(visibility);
    dialog.setrgbcolor(redVal, greenVal, blueVal);
    if (dialog.exec() == QDialog::Accepted) {
        QString name = dialog.getText();
        QString red = QString::number(dialog.redEdit());
        QString green = QString::number(dialog.greenEdit());
        QString blue = QString::number(dialog.blueEdit());
        QString visible = QString::number(dialog.visibletick());
        selectedPart->set(0, name);
        selectedPart->setColour(dialog.redEdit(), dialog.greenEdit(), dialog.blueEdit());
        if (visible == "1") {
            selectedPart->set(1, "true");
            selectedPart->setVisible(1);
        }
        else {
            selectedPart->set(1, "false");
            selectedPart->setVisible(0);
        }
        emit statusUpdateMessage(QString("Name Changed to ") + name + QString(", RGB color value : ") + red + "," + green + "," + blue  + QString(",visible : " + visible), 0);
    }
    updateChildren(selectedPart, dialog.redEdit(), dialog.greenEdit(), dialog.blueEdit(), dialog.visibletick());
}

/**
 * @brief Update the render window by removing all actors and updating from the tree.
 *
 * This function updates the render window by removing all actors and then updating from the tree.
 */
void MainWindow::updateRender() {
    /**Update the render window by remove all actor
    * update rander from tree to rerender
    */
    renderer->RemoveAllViewProps();
    for (int i = 0; i < partList->rowCount(QModelIndex()); i++) {
        updateRenderFromTree(partList->index(i, 0, QModelIndex()));
    }
    renderer->Render();
}

/**
 * @brief Update the render window from the tree.
 *
 * This function updates the render window from the tree by adding actors for each model part.
 */
void MainWindow::updateRenderFromTree(const QModelIndex& index) {
    if (index.isValid()) {
        
        ModelPart* selectedPart = static_cast<ModelPart*>(index.internalPointer());
        auto actor = selectedPart->getActor();
        renderer->AddActor(actor);
        qDebug() << "Updating " << selectedPart->data(0);
    }
    if (!partList->hasChildren(index) || (index.flags() & Qt::ItemNeverHasChildren)) {
        return;
    }
    int rows = partList->rowCount(index);
    for (int i = 0; i < rows; i++) {
        updateRenderFromTree(partList->index(i, 0, index));
    }
}

/**
 * @brief Update children model parts recursively.
 *
 * This function updates the color and visibility of children model parts recursively.
 */
void MainWindow::updateChildren(ModelPart* parent, int red, int green, int blue, bool isVisible) {
    for (int i = 0; i < parent->childCount(); i++) {
        ModelPart* child = parent->child(i);

        child->setColour(red, green, blue);
        child->setVisible(isVisible);
        updateChildren(child, red, green, blue, isVisible);
    }
}

/**
 * @brief Handle the value changed signal of the horizontal slider.
 *
 * This function adjusts the intensity of the light source based on the slider value, updates the label text with the intensity value,
 * and updates the renderer accordingly.
 *
 * @param value The new value of the horizontal slider.
 */
void MainWindow::on_horizontalSlider_1_valueChanged(int value)
{
    QModelIndex index = ui->treeView->currentIndex();
    ModelPart* selectedPart = static_cast<ModelPart*>(index.internalPointer());
    double Intensity = (value / 100.0);
    light->SetIntensity(Intensity);

    ui->label_Slider_1_Value->setText(QString::number(Intensity));
}

/**
 * @brief Reset the camera view.
 *
 * This function resets the camera view to its default position.
 */
void MainWindow::resetCam() {
    /**Reset camera view function*/
    renderer->ResetCamera();
    renderer->GetActiveCamera()->Azimuth(30);
    renderer->GetActiveCamera()->Elevation(30);
    renderer->ResetCameraClippingRange();

}

/**
 * @brief Handle the action triggered to delete a model part.
 *
 * This function removes the selected model part from the renderer and the model, and updates the status message accordingly.
 */
void MainWindow::on_actionDelete_triggered()
{
    QModelIndex index = ui->treeView->currentIndex();
    ModelPart* selectedPart = static_cast<ModelPart*>(index.internalPointer());

    if (selectedPart != nullptr) {
        vtkSmartPointer<vtkActor> childActor = selectedPart->getActor();
        renderer->RemoveActor(childActor);
        emit statusUpdateMessage(QString("Delete File action triggered: ") + selectedPart->data(0).toString(), 0);

        ModelPart* parentPart = selectedPart->parentItem();
        if (parentPart != nullptr) {
            parentPart->removeChild(selectedPart);
        }
    }
}

/**
 * update render from tree for VR rendering function
 * This function uses iteration to loop through the tree and detect valid items and prepare them for rendering
 * @param index is the index used for iteration
 *
 */
void MainWindow::updateVRRenderFromTree(const QModelIndex& index) {
    if (index.isValid()) {

        ModelPart* selectedPart = static_cast<ModelPart*>(index.internalPointer());
        qDebug() << "Updating " << selectedPart->data(0);
        
        if (selectedPart) {
            vtkSmartPointer<vtkActor> a = selectedPart->getNewActor();
            if (a) {
                vrThread->addActorOffline(a);
            }
        }

    }
    if (!partList->hasChildren(index) || (index.flags() & Qt::ItemNeverHasChildren)) {
        return;
    }
    int rows = partList->rowCount(index);
    for (int i = 0; i < rows; i++) {
        updateVRRenderFromTree(partList->index(i, 0, index));
    }
}
/**
 * Start VR function
 * This function renders all items from the tree and start VR rendering
 *
 */
void MainWindow::on_actionStart_VR_triggered()
{
    qDebug() << "VR triggered";

    vrThread = new VRRenderThread(this);

    updateVRRenderFromTree(partList->index(0, 0, QModelIndex()));
     
    vrThread->start();
  

}

/**
 * @brief Slot function for handling state change of a checkbox used for applying clip filter.
 *
 * This function is called when the state of a checkbox changes. If the new state
 * is checked (arg1 is non-zero), it emits a status update message indicating that
 * the clip filter has been applied. It then sets the flag 'isClippingApplied' to 1
 * and applies clip filter if a part is selected and has a valid source.
 *
 * If the new state is unchecked (arg1 is zero), it emits a status update message
 * indicating that the clip filter is not applied. It sets 'isClippingApplied' to 0
 * and applies part filters if a part is selected and has a valid source.
 *
 * @param arg1 The new state of the checkbox (0 for unchecked, non-zero for checked).
 */
void MainWindow::on_checkBox_stateChanged(int arg1)
{
    if (arg1)
    {
        emit statusUpdateMessage(QString("Clip filter applied"), 0);
        isClippingApplied = 1;
        //applyFilters();
        if(selectedPart!=nullptr)
            if (selectedPart->getSource()!=nullptr)
                applyPartFilters();
    }
    else
    {
        emit statusUpdateMessage(QString("Clip filter not applied"), 0);
        isClippingApplied = 0;
        //applyFilters();
        if (selectedPart != nullptr)
            if (selectedPart->getSource() != nullptr)
                applyPartFilters();
    }
}

/**
 * @brief Slot function for handling state change of a checkbox used for applying shrink filter.
 *
 * This function is called when the state of a checkbox changes. If the new state
 * is checked (arg1 is non-zero), it emits a status update message indicating that
 * the shrink filter has been applied. It then sets the flag 'isShrinkingApplied' to 1
 * and applies shrink filter if a part is selected and has a valid source.
 *
 * If the new state is unchecked (arg1 is zero), it emits a status update message
 * indicating that the shrink filter is not applied. It sets 'isShrinkingApplied' to 0
 * and applies part filters if a part is selected and has a valid source.
 *
 * @param arg1 The new state of the checkbox (0 for unchecked, non-zero for checked).
 */
void MainWindow::on_checkBox_2_stateChanged(int arg1)
{
    if (arg1)
    {
        emit statusUpdateMessage(QString("Shrink filter applied"), 0);
        isShrinkingApplied = 1;
        //applyFilters();
        if (selectedPart != nullptr)
            if (selectedPart->getSource() != nullptr)
                applyPartFilters();
    }
    else
    {
        emit statusUpdateMessage(QString("Shrink filter not applied"), 0);
        isShrinkingApplied = 0;
        //applyFilters();
        if (selectedPart != nullptr)
            if(selectedPart->getSource() != nullptr)
                applyPartFilters();
    }  
}

/**
 * @brief Applies part filters based on the current state of clipping and shrinking.
 *
 * This function applies filters to a selected part based on the current state of clipping
 * and shrinking flags. If both clipping and shrinking are applied, it applies a clipping
 * filter followed by a shrinking filter. If only clipping is applied, it applies a clipping
 * filter alone. If only shrinking is applied, it applies a shrinking filter alone. If neither
 * clipping nor shrinking is applied, it sets the input connection directly from the selected
 * part's source to its mapper.
 */

void MainWindow::applyPartFilters()
{
    vtkSmartPointer<vtkClipDataSet> clipFilter = vtkSmartPointer<vtkClipDataSet>::New();
    vtkSmartPointer<vtkShrinkFilter> shrinkFilter = vtkSmartPointer<vtkShrinkFilter>::New();

    if (isClippingApplied && isShrinkingApplied)
    {
        // This will apply a clipping plane whose normal is the x-axis that crosses the x-axis at x=0
        vtkSmartPointer<vtkPlane> planeLeft = vtkSmartPointer<vtkPlane>::New();
        planeLeft->SetOrigin(0.0, 0.0, 0.0);
        planeLeft->SetNormal(-1.0, 0.0, 0.0);
        //clipFilter = vtkSmartPointer<vtkClipDataSet>::New();
        clipFilter->SetInputConnection(selectedPart->getSource()->GetOutputPort());
        clipFilter->SetClipFunction(planeLeft.Get());

        // Create a vtkShrinkFilter object
        //shrinkFilter = vtkSmartPointer<vtkShrinkFilter>::New();
        // Set the input connection for the shrink filter
        shrinkFilter->SetInputConnection(clipFilter->GetOutputPort());
        // Set the shrink factor (0.8 in this case, meaning 20% shrinkage)
        shrinkFilter->SetShrinkFactor(0.8);
        // Update the shrink filter to process the input data
        shrinkFilter->Update();

        selectedPart->getMapper()->SetInputConnection(shrinkFilter->GetOutputPort());
    }
    else if (isClippingApplied)
    {
        // This will apply a clipping plane whose normal is the x-axis that crosses the x-axis at x=0
        vtkSmartPointer<vtkPlane> planeLeft = vtkSmartPointer<vtkPlane>::New();
        planeLeft->SetOrigin(0.0, 0.0, 0.0);
        planeLeft->SetNormal(-1.0, 0.0, 0.0);
        //clipFilter = vtkSmartPointer<vtkClipDataSet>::New();
        clipFilter->SetInputConnection(selectedPart->getSource()->GetOutputPort());
        clipFilter->SetClipFunction(planeLeft.Get());
        selectedPart->getMapper()->SetInputConnection(clipFilter->GetOutputPort());

    }
    else if (isShrinkingApplied)
    {
        // Create a vtkShrinkFilter object
        //shrinkFilter = vtkSmartPointer<vtkShrinkFilter>::New();
        // Set the input connection for the shrink filter
        shrinkFilter->SetInputConnection(selectedPart->getSource()->GetOutputPort());
        // Set the shrink factor (0.8 in this case, meaning 20% shrinkage)
        shrinkFilter->SetShrinkFactor(0.8);
        // Update the shrink filter to process the input data
        shrinkFilter->Update();

        selectedPart->getMapper()->SetInputConnection(shrinkFilter->GetOutputPort());
    }
    else
    {
        selectedPart->getMapper()->SetInputConnection(selectedPart->getSource()->GetOutputPort());
    }


    selectedPart->getActor()->SetMapper(selectedPart->getMapper());
    selectedPart->getActor()->GetProperty()->SetColor(1., 0., 0.35);
    //renderer->AddActor(selectedPart->getActor());
    renderer->RemoveAllViewProps();
    vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
    actor->SetMapper(selectedPart->getMapper());
    actor->GetProperty()->SetColor(1., 0., 0.35);
    renderer->AddActor(actor);

   // updateRender();
    renderer->GetRenderWindow()->Render();
}

/**
 * @brief Applies filters to a cylinder based on the current state of clipping and shrinking.
 *
 * This function applies filters to a cylinder based on the current state of clipping
 * and shrinking flags. If both clipping and shrinking are applied, it applies a clipping
 * filter followed by a shrinking filter. If only clipping is applied, it applies a clipping
 * filter alone. If only shrinking is applied, it applies a shrinking filter alone. If neither
 * clipping nor shrinking is applied, it sets the input connection directly from the cylinder
 * to its mapper.
 */

void MainWindow::applyFilters()
{
    vtkSmartPointer<vtkClipDataSet> clipFilter = vtkSmartPointer<vtkClipDataSet>::New();
    vtkSmartPointer<vtkShrinkFilter> shrinkFilter = vtkSmartPointer<vtkShrinkFilter>::New();
    if (isClippingApplied && isShrinkingApplied)
    {
        // This will apply a clipping plane whose normal is the x-axis that crosses the x-axis at x=0
        vtkSmartPointer<vtkPlane> planeLeft = vtkSmartPointer<vtkPlane>::New();
        planeLeft->SetOrigin(0.0, 0.0, 0.0);
        planeLeft->SetNormal(-1.0, 0.0, 0.0);
        //clipFilter = vtkSmartPointer<vtkClipDataSet>::New();
        clipFilter->SetInputConnection(cylinder->GetOutputPort());
        clipFilter->SetClipFunction(planeLeft.Get());

        // Create a vtkShrinkFilter object
        //shrinkFilter = vtkSmartPointer<vtkShrinkFilter>::New();
        // Set the input connection for the shrink filter
        shrinkFilter->SetInputConnection(clipFilter->GetOutputPort());
        // Set the shrink factor (0.8 in this case, meaning 20% shrinkage)
        shrinkFilter->SetShrinkFactor(0.8);
        // Update the shrink filter to process the input data
        shrinkFilter->Update();

        cylinderMapper->SetInputConnection(shrinkFilter->GetOutputPort());
    }
    else if (isClippingApplied)
    {
        // This will apply a clipping plane whose normal is the x-axis that crosses the x-axis at x=0
        vtkSmartPointer<vtkPlane> planeLeft = vtkSmartPointer<vtkPlane>::New();
        planeLeft->SetOrigin(0.0, 0.0, 0.0);
        planeLeft->SetNormal(-1.0, 0.0, 0.0);
        //clipFilter = vtkSmartPointer<vtkClipDataSet>::New();
        clipFilter->SetInputConnection(cylinder->GetOutputPort());
        clipFilter->SetClipFunction(planeLeft.Get());
        cylinderMapper->SetInputConnection(clipFilter->GetOutputPort());
    }
    else if (isShrinkingApplied)
    {
        // Create a vtkShrinkFilter object
        //shrinkFilter = vtkSmartPointer<vtkShrinkFilter>::New();
        // Set the input connection for the shrink filter
        shrinkFilter->SetInputConnection(cylinder->GetOutputPort());
        // Set the shrink factor (0.8 in this case, meaning 20% shrinkage)
        shrinkFilter->SetShrinkFactor(0.8);
        // Update the shrink filter to process the input data
        shrinkFilter->Update();

        cylinderMapper->SetInputConnection(shrinkFilter->GetOutputPort());
    }
    else
    {
        cylinderMapper->SetInputConnection(cylinder->GetOutputPort());
    }
    cylinderActor->SetMapper(cylinderMapper);
    cylinderActor->GetProperty()->SetColor(1., 0., 0.35);
    renderer->AddActor(cylinderActor);
    renderer->GetRenderWindow()->Render();

}
/**
 * apply filter for VR function
 * This function applys filters to the VR rendering
 *
 */

/*void MainWindow::applyVRFilters()
{
    vtkSmartPointer<vtkClipDataSet> clipFilter = vtkSmartPointer<vtkClipDataSet>::New();
    vtkSmartPointer<vtkShrinkFilter> shrinkFilter = vtkSmartPointer<vtkShrinkFilter>::New();

    if (isClippingApplied && isShrinkingApplied)
    {
        // This will apply a clipping plane whose normal is the x-axis that crosses the x-axis at x=0
        vtkSmartPointer<vtkPlane> planeLeft = vtkSmartPointer<vtkPlane>::New();
        planeLeft->SetOrigin(0.0, 0.0, 0.0);
        planeLeft->SetNormal(-1.0, 0.0, 0.0);
        //clipFilter = vtkSmartPointer<vtkClipDataSet>::New();
        clipFilter->SetInputConnection(selectedPart->getSource()->GetOutputPort());
        clipFilter->SetClipFunction(planeLeft.Get());

        // Create a vtkShrinkFilter object
        //shrinkFilter = vtkSmartPointer<vtkShrinkFilter>::New();
        // Set the input connection for the shrink filter
        shrinkFilter->SetInputConnection(clipFilter->GetOutputPort());
        // Set the shrink factor (0.8 in this case, meaning 20% shrinkage)
        shrinkFilter->SetShrinkFactor(0.8);
        // Update the shrink filter to process the input data
        shrinkFilter->Update();

        selectedPart->getMapper()->SetInputConnection(shrinkFilter->GetOutputPort());
    }
    else if (isClippingApplied)
    {
        // This will apply a clipping plane whose normal is the x-axis that crosses the x-axis at x=0
        vtkSmartPointer<vtkPlane> planeLeft = vtkSmartPointer<vtkPlane>::New();
        planeLeft->SetOrigin(0.0, 0.0, 0.0);
        planeLeft->SetNormal(-1.0, 0.0, 0.0);
        //clipFilter = vtkSmartPointer<vtkClipDataSet>::New();
        clipFilter->SetInputConnection(selectedPart->getSource()->GetOutputPort());
        clipFilter->SetClipFunction(planeLeft.Get());
        selectedPart->getMapper()->SetInputConnection(clipFilter->GetOutputPort());

    }
    else if (isShrinkingApplied)
    {
        // Create a vtkShrinkFilter object
        //shrinkFilter = vtkSmartPointer<vtkShrinkFilter>::New();
        // Set the input connection for the shrink filter
        shrinkFilter->SetInputConnection(selectedPart->getSource()->GetOutputPort());
        // Set the shrink factor (0.8 in this case, meaning 20% shrinkage)
        shrinkFilter->SetShrinkFactor(0.8);
        // Update the shrink filter to process the input data
        shrinkFilter->Update();

        selectedPart->getMapper()->SetInputConnection(shrinkFilter->GetOutputPort());
    }
    else
    {
        selectedPart->getMapper()->SetInputConnection(selectedPart->getSource()->GetOutputPort());
    }


    selectedPart->getActor()->SetMapper(selectedPart->getMapper());
    selectedPart->getActor()->GetProperty()->SetColor(1., 0., 0.35);
    //renderer->AddActor(selectedPart->getActor());
    renderer->RemoveAllViewProps();
    vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
    actor->SetMapper(selectedPart->getMapper());
    actor->GetProperty()->SetColor(1., 0., 0.35);
    renderer->AddActor(actor);

    // updateRender();
    renderer->GetRenderWindow()->Render();
}*/

