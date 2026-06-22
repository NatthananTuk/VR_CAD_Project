/**     @file ModelPart.cpp
  *
  *     EEEE2076 - Software Engineering & VR Project
  *
  *     Template for model parts that will be added as treeview items
  *
  *     P Evans 2022
  */

#include "ModelPart.h"


/*installed the VTK library
* pointer, set data mapper, STL file reader, poly data mapper, create actor, set property, render screen, camera 
 */
#include <vtkSmartPointer.h>
#include <vtkPlane.h>
#include <vtkClipDataSet.h>
#include <vtkShrinkFilter.h>
#include <vtkDataSetMapper.h>
#include <vtkSTLReader.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkProperty.h> 
#include <vtkRenderer.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkRenderWindow.h>
#include <vtkCamera.h>

using namespace std;

/**
 * @brief Constructor for the ModelPart class.
 *
 * Initializes a ModelPart object with the given data and parent.
 *
 * @param data A list of QVariant objects representing the data associated with this model part.
 * @param parent Pointer to the parent ModelPart object.
 */
ModelPart::ModelPart(const QList<QVariant>& data, ModelPart* parent )
    : m_itemData(data), m_parentItem(parent) {
    RED = 0;
    GREEN = 0;
    BLUE = 0;
    /* Generate the model part under the selected parent, set the default color of the model part */
}

/**
 * @brief Destructor for the ModelPart class.
 *
 * Cleans up memory by deleting all child items.
 */
ModelPart::~ModelPart() {
    qDeleteAll(m_childItems);
    /*Destructor for ModelPart class*/
}

/**
 * @brief Add another model part as a child of this part.
 * 
 * The added model part will appear as a sub-branch in the treeview.
 * 
 * @param item Pointer to the model part to be added as a child.
 */
void ModelPart::appendChild( ModelPart* item ) {
    /* Add another model part as a child of this part
     * (it will appear as a sub-branch in the treeview)
     */
    item->m_parentItem = this;
    m_childItems.append(item);
}

/**
 * @brief Remove a model part from the children of this part.
 *
 * The removed model part will disappear from the treeview.
 *
 * @param item Pointer to the model part to be removed.
 */
void ModelPart::removeChild(ModelPart* item) {
    /* Remove a model part from the children of this part
     * (it will disappear from the treeview)
     */
    int index = m_childItems.indexOf(item);
    if (index != -1) {
        m_childItems.removeAt(index);
    }
}

/**
 * @brief Return pointer to child item in the specified row below this item.
 *
 * @param row The index of the child item.
 * @return Pointer to the child item at the specified row.
 */
ModelPart* ModelPart::child( int row ) {
    /* Return pointer to child item in row below this item.
     */
    if (row < 0 || row >= m_childItems.size())
        return nullptr;
    return m_childItems.at(row);
}

/**
 * @brief Count the number of child items.
 *
 * @return The number of child items.
 */
int ModelPart::childCount() const {
    /* Count number of child items
     */
    return m_childItems.count();
}

/**
 * @brief Count the number of columns (properties) that this item has.
 *
 * @return The number of columns.
 */
int ModelPart::columnCount() const {
    /* Count number of columns (properties) that this item has.
     */
    return m_itemData.count();
}

/**
 * @brief Return the data associated with a column of this item.
 *
 * @param column The index of the column.
 * @return The data associated with the specified column.
 */
QVariant ModelPart::data(int column) const {
    /* Return the data associated with a column of this item 
     *  Note on the QVariant type - it is a generic placeholder type
     *  that can take on the type of most Qt classes. It allows each 
     *  column or property to store data of an arbitrary type.
     */
    if (column < 0 || column >= m_itemData.size())
        return QVariant();
    return m_itemData.at(column);
}

/**
 * @brief Set the data associated with a column of this item.
 *
 * @param column The index of the column.
 * @param value The new value to be set.
 */
void ModelPart::set(int column, const QVariant &value) {
    /* Set the data associated with a column of this item 
     */
    if (column < 0 || column >= m_itemData.size())
        return;

    m_itemData.replace(column, value);
}

/**
 * @brief Return the parent item of this item.
 *
 * @return Pointer to the parent item.
 */
ModelPart* ModelPart::parentItem() {
    return m_parentItem;
}

/**
 * @brief Return the row index of this item, relative to its parent.
 *
 * @return The row index of this item.
 */
int ModelPart::row() const {
    /* Return the row index of this item, relative to it's parent.
     */
    if (m_parentItem)
        return m_parentItem->m_childItems.indexOf(const_cast<ModelPart*>(this));
    return 0;
}

/**
 * @brief Set the RGB color of the model part.
 *
 * @param R The red component of the color.
 * @param G The green component of the color.
 * @param B The blue component of the color.
 */
void ModelPart::setColour(const unsigned char R, const unsigned char G, const unsigned char B) {
    /* Set RGB color  of the model part*/
    RED = R;
    GREEN = G;
    BLUE = B;

    if (actor) {
        actor->GetProperty()->SetColor(RED / 255.0, GREEN / 255.0 , BLUE / 255.0);
    }
  
}

/**
 * @brief Get the red component of the model part's color.
 *
 * @return The red component value.
 */
unsigned char ModelPart::getColourR() {
    /* getter function for RED color value */
    return RED;   
}

/**
 * @brief Get the green component of the model part's color.
 *
 * @return The green component value.
 */
unsigned char ModelPart::getColourG() {
    /* getter function for GREEN color value */
    return GREEN;   
}

/**
 * @brief Get the blue component of the model part's color.
 *
 * @return The blue component value.
 */
unsigned char ModelPart::getColourB() {
    /* getter function for BLUE color value */
    return BLUE;   
}

/**
 * @brief Set the visibility of the model part.
 *
 * @param isVisible Whether the model part should be visible or not.
 */
void ModelPart::setVisible(bool isVisible) {
    /* set visible */
    if (actor) {
        actor->SetVisibility(isVisible);
    }
}

/**
 * @brief Get the visibility status of the model part.
 *
 * @return The visibility status.
 */
bool ModelPart::visible() {
    /* return false  */
    return false;
}

/**
 * @brief Load an STL file and create mapper and actor.
 *
 * This function loads an STL file, creates a mapper, and initializes an actor
 * to visualize the loaded STL geometry.
 *
 * @param fileName The file path of the STL file to be loaded.
 */
void ModelPart::loadSTL( QString fileName ) {
    /* Load an STL file and create mapper , actor */
    
    /* 1. Use the vtkSTLReader class to load the STL file */

    file = vtkSTLReader::New();
    QByteArray files = fileName.toLocal8Bit();
    const char* constfilename = files.data();
    file->SetFileName(constfilename);
    file->Update();

    /* 2. Initialise the part's vtkMapper */
    mapper =  vtkDataSetMapper::New();

    mapper->SetInputConnection(file->GetOutputPort());
    /* 3. Initialise the part's vtkActor and link to the mapper */
    actor = vtkActor::New();
    actor->SetMapper(mapper);
    actor->GetProperty()->SetColor(1., 0., 0.35);
    actor->RotateX(30.0);
    actor->RotateY(-45.0);
}

/**
 * @brief Gets the actor associated with the model part.
 *
 * This function retrieves the actor associated with the model part. If the
 * mapper pointer is empty, indicating that the mapper is not set or does not
 * exist, an error message is printed, and nullptr is returned.
 *
 * @return A pointer to the actor if it exists; otherwise, nullptr.
 *
 */
vtkSmartPointer<vtkActor> ModelPart::getActor() {  
    if (!actor) {
        qDebug() << "Error: Actor is empty.";
        return nullptr;
    }
    return actor;
    /* Needs to return a smart pointer to the vtkActor to allow
     * part to be rendered.
     */
}

/*void ModelPart::setActor(vtkSmartPointer<vtkActor> a) {
    this->actor = a;
}*/

/**
 * @brief Gets the mapper associated with the model part.
 *
 * This function retrieves the mapper associated with the model part. If the
 * mapper pointer is empty, indicating that the mapper is not set or does not
 * exist, an error message is printed, and nullptr is returned.
 *
 * @return A pointer to the mapper if it exists; otherwise, nullptr.
 *
 */
vtkSmartPointer<vtkMapper> ModelPart::getMapper() {
    if (!mapper) {
        qDebug() << "Error: Mapper is empty.";
        return nullptr;
    }
    return mapper;
}

/**
 * @brief Gets the source STL reader for the model part.
 *
 * This function retrieves the source STL reader associated with the model part.
 * If the file pointer is empty, indicating that the file is not loaded or does
 * not exist, an error message is printed and nullptr is returned.
 *
 * @return A pointer to the source STL reader if the file is loaded and exists;
 *         otherwise, nullptr.
 *
 */

vtkSmartPointer<vtkSTLReader> ModelPart::getSource() {
    if (!file) {
        qDebug() << "Error: File is empty.("<<data(0)<<")";
        return nullptr;
    }
    return file;
}

/**
 * @brief Gets a new vtkActor for rendering in VR.
 *
 * This function is a placeholder that will be used to create a new vtkActor for rendering
 * a part in virtual reality (VR). The default mapper and actor combination can only be
 * used to render the part in the graphical user interface (GUI), and cannot be used for
 * VR rendering. Therefore, this function creates a new mapper and actor combination for VR use.
 *
 * @return A pointer to the new vtkActor for VR rendering. If the current mapper is not set,
 *         or if the file or VRMapper is empty, it returns nullptr.
 *
 */

vtkSmartPointer<vtkActor> ModelPart::getNewActor() {
    /* 
     * The default mapper/actor combination can only be used to render the part in 
     * the GUI, it CANNOT also be used to render the part in VR. This means you need
     * to create a second mapper/actor combination for use in VR - that is the role
     * of this function. */
     /* 1. Create new mapper */

    if (!mapper) {
        return nullptr;
    }

    vtkSmartPointer<vtkPolyData>pd = vtkSmartPointer<vtkPolyData>::New();
    pd->DeepCopy(mapper->GetInputDataObject(0, 0));
    
    vtkSmartPointer<vtkPolyDataMapper> newMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    if (!file)
    {
        qDebug() << "File is empty";
        return nullptr;
    }
    if (!newMapper)
    {
        qDebug() << "VRMapper is empty";
        return nullptr;
    }
    newMapper->SetInputDataObject(pd);
     /* 2. Create new actor and link to mapper */
    vtkSmartPointer<vtkActor> newActor = vtkSmartPointer<vtkActor>::New();
    newActor->SetMapper(newMapper);
    newActor->SetProperty(actor->GetProperty());
    newActor->GetProperty()->SetColor(1., 0., 0.35);
     /* 3. Link the vtkProperties of the original actor to the new actor. This means 
      *    if you change properties of the original part (colour, position, etc), the
      *    changes will be reflected in the GUI AND VR rendering.
           
      *    See the vtkActor documentation, particularly the GetProperty() and SetProperty()
      *    functions.
      */
    /* The new vtkActor pointer must be returned here */
    /*if (!newActor)
    {
        qDebug() << "VRActor is empty";
        return nullptr;
    }*/
    return newActor;
}