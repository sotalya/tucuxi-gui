set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)

### Build
set(GUIUTILS_HEADER_FILES
    src/controllers/abstractviewcontroller.h
    src/controllers/adjustmenttabcontroller.h
    src/controllers/covariatetabcontroller.h
    src/controllers/dosagetabcontroller.h
    src/controllers/drugtabcontroller.h
    src/controllers/interpretationcontroller.h
    src/controllers/measuretabcontroller.h
    src/controllers/targettabcontroller.h
    src/controllers/validationtabcontroller.h

    src/models/abstractentitylistmodel.h
    src/models/abstractentitymodel.h
    src/models/partialrequestlistmodel.h
    src/models/sortfilterentitylistproxymodel.h

    src/widgets/persistentfiledialog.h
    src/widgets/validatedrugdialog.h

    src/appglobals.h
    src/appmode.h
    src/calculationcontroller.h
    src/chartdatacontroller.h
    src/demorequestfileclient.h
    src/demorequestsclient.h
    src/drugtohtml.h
    src/fakepatientscreator.h
    src/flowcontroller.h
    src/mainwindowcontroller.h
    src/multithreadedcalculationcontroller.h
    src/predictionspeccopier.h
    src/requestscontroller.h
    src/startupscreen.h
    src/startupwindow.h
    src/unavailablefunctionality.h
    src/websocketclientwrapper.h
    src/websockettransport.h

    errors_guiutils.h
)

set(GUIUTILS_SOURCE_FILES
    src/controllers/abstractviewcontroller.cpp
    src/controllers/adjustmenttabcontroller.cpp
    src/controllers/covariatetabcontroller.cpp
    src/controllers/dosagetabcontroller.cpp
    src/controllers/drugtabcontroller.cpp
    src/controllers/interpretationcontroller.cpp
    src/controllers/measuretabcontroller.cpp
    src/controllers/targettabcontroller.cpp
    src/controllers/validationtabcontroller.cpp

    src/models/abstractentitylistmodel.cpp
    src/models/abstractentitymodel.cpp
    src/models/partialrequestlistmodel.cpp
    src/models/sortfilterentitylistproxymodel.cpp

    src/widgets/persistentfiledialog.cpp
    src/widgets/validatedrugdialog.cpp

    src/appglobals.cpp
    src/appmode.cpp
    src/calculationcontroller.cpp
    src/chartdatacontroller.cpp
    src/demorequestfileclient.cpp
    src/demorequestsclient.cpp
    src/drugtohtml.cpp
#    src/ezchart.cpp
    src/fakepatientscreator.cpp
    src/flowcontroller.cpp
    src/mainwindowcontroller.cpp
    src/multithreadedcalculationcontroller.cpp
    src/predictionspeccopier.cpp
    src/requestscontroller.cpp
    src/startupscreen.cpp
    src/startupwindow.cpp
    src/unavailablefunctionality.cpp
    src/websocketclientwrapper.cpp
    src/websockettransport.cpp
)

set(GUIUTILS_RESOURCES_FILES
    qml/qml.qrc

    resources/guiutils.qrc
)

set(GUIUTILS_FORM_FILES
    src/widgets/validatedrugdialog.ui
)

set(GUIUTILS_QML_FILES
    qml/controls/AdjustmentDialog.qml
    qml/controls/AdjustmentTab.qml
    qml/controls/ApplicationBarButton.qml
    qml/controls/ApplicationBar.qml
    qml/controls/Chart.qml
    qml/controls/CovariateDialog.qml
    qml/controls/CovariateTab.qml
    qml/controls/DatePicker.qml
    qml/controls/DemoBanner.qml
    qml/controls/DialogBase.qml
    qml/controls/DosageDialog.qml
    qml/controls/DosageTab.qml
    qml/controls/DrugInfo.qml
    qml/controls/DrugTab.qml
    qml/controls/EntityBlockEnd.qml
    qml/controls/EntityBlock.qml
    qml/controls/EntityCheckBox.qml
    qml/controls/EntityComboBox.qml
    qml/controls/EntityHeaderEnd.qml
    qml/controls/EntityLabel.qml
    qml/controls/EntityListDelegateItem.qml
    qml/controls/EntityListDelegate.qml
    qml/controls/EntityListHeaderImage.qml
    qml/controls/EntityListHeaderItem.qml
    qml/controls/EntityListHeader.qml
    qml/controls/EntityListImage.qml
    qml/controls/EntityList.qml
    qml/controls/EntityListView.qml
    qml/controls/EntitySpinBoxList.qml
    qml/controls/EntitySpinBox.qml
    qml/controls/EntityTextField.qml
    qml/controls/EntityTitle.qml
    qml/controls/EntityToolTip.qml
    qml/controls/EntityView.qml
    qml/controls/FlowInformationPanel.qml
    qml/controls/FlowMenuButton.qml
    qml/controls/FlowMenu.qml
    qml/controls/Flow.qml
    qml/controls/GraphSettingsDialog.qml
    qml/controls/MeasureDialog.qml
    qml/controls/MeasureTab.qml
    qml/controls/PatientTab.qml
    qml/controls/RawRequest.qml
    qml/controls/ReportTab.qml
    qml/controls/RequestList.qml
    qml/controls/SentencePaletteDialog.qml
    qml/controls/SentenceShortcutDialog.qml
    qml/controls/SettingsDialog.qml
    qml/controls/Status.qml
    qml/controls/TargetDialog.qml
    qml/controls/TargetTab.qml
    qml/controls/TimePicker.qml
    qml/controls/TooltipArea.qml
    qml/controls/ToolTips.qml
    qml/controls/TucuButton.qml
    qml/controls/TucuCalendar.qml
    qml/controls/UncastedListView.qml
    qml/controls/ValidationTab.qml
    qml/controls/ValidationTextDialog.qml
    qml/controls/WelcomeInfo.qml

    qml/styles/Style.qml

    qml/windows/MainWindowGuiTest.qml
    qml/windows/MainWindow.qml
    qml/windows/StartupButton.qml
    qml/windows/StartupScreen.qml
    qml/windows/StartupWindow.qml

    qml/EntityTextValueEntry.qml
    qml/GoodnessOfFitDialog.qml
    qml/SampleTimePredictionDialog.qml
)

if(config_externalreport)
    # TODO Add externalreport configs
endif(config_externalreport)

add_library(guiutils
                STATIC
                    ${GUIUTILS_HEADER_FILES}
                    ${GUIUTILS_SOURCE_FILES}
                    ${GUIUTILS_RESOURCES_FILES}
                    ${GUIUTILS_FORM_FILES}
)

target_include_directories(guiutils
                PUBLIC
                    ${CMAKE_CURRENT_SOURCE_DIR}
                    ${CMAKE_CURRENT_SOURCE_DIR}/icons
                    ${CMAKE_CURRENT_SOURCE_DIR}/qml
                    ${CMAKE_CURRENT_SOURCE_DIR}/reports
                    ${CMAKE_CURRENT_SOURCE_DIR}/resources
                    ${CMAKE_CURRENT_SOURCE_DIR}/src
                    ${CMAKE_CURRENT_SOURCE_DIR}/src/controllers
                    ${CMAKE_CURRENT_SOURCE_DIR}/src/models
                    ${CMAKE_CURRENT_SOURCE_DIR}/src/widgets
                PRIVATE
                    ${CORE_INCLUDES}
                    ${ADMIN_INCLUDES}
                    ${APPUTILS_INCLUDES}
                    ${REST_INCLUDES}
                    ${FLATREQUESTS_INCLUDES}
                    ${TUCUXI_BASE_DIR_INCLUDE}
                    ${LIBS_INCLUDES}
)

# Translations
set(translation_files
      trans/guiutils_fr.ts
)
qt_add_translations(guiutils SOURCES ${GUIUTILS_HEADER_FILES} ${GUIUTILS_SOURCE_FILES} ${GUIUTILS_QML_FILES} TS_FILES ${translation_files})

target_link_libraries(guiutils
                PRIVATE
                    core
                    admin
                    apputils
                    rest
                    flatrequests
                    ${QT_COMPONENTS}
)

# Install rules
include(GNUInstallDirs)
install(TARGETS guiutils
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
