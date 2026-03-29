<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="fr_FR">
<context>
    <name>GraphSettingsDialog</name>
    <message>
        <location filename="../qml/controls/GraphSettingsDialog.qml" line="370"/>
        <source>Percentiles</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/GraphSettingsDialog.qml" line="411"/>
        <source>General Settings</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>SettingsDialog</name>
    <message>
        <location filename="../qml/controls/SettingsDialog.qml" line="157"/>
        <source>Analyst</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/SettingsDialog.qml" line="162"/>
        <source>General</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/SettingsDialog.qml" line="167"/>
        <source>Sentences</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/SettingsDialog.qml" line="459"/>
        <location filename="../qml/controls/SettingsDialog.qml" line="486"/>
        <source>Browse...</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>ToolTips</name>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="8"/>
        <source>Save the current clinical interpretation: Not available in the demo version.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="9"/>
        <source>Save the current clinical interpretation.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="10"/>
        <source>Start a new clinical interpretation</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="11"/>
        <source>Get the list of pending requests (concentration results to interpret)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="12"/>
        <location filename="../qml/controls/ToolTips.qml" line="241"/>
        <source>Quit Tucuxi</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="13"/>
        <source>Application settings</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="14"/>
        <source>Help</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="15"/>
        <source>About Tucuxi</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="18"/>
        <source>This tab is to enter information about the patient,&lt;br/&gt;
                                such as birthdate and gender that may be used as pharmacokinetic covariates,&lt;br/&gt;
                                or administrative data needed to attach the report to the medical record.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="22"/>
        <source>This tab is to select the medicinal drug analyzed&lt;br/&gt;
                                and the model to support the clinical interpretation of the result. &lt;br/&gt;
                                For a given drug, several models might be available, corresponding to various domains of application.&lt;br/&gt;
                                The appropriate model can be chosen according to the reference of its publication.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="27"/>
        <source>This tab is to enter the current dosage and the dosage history. &lt;br/&gt;
                                Use the &lt;img src=&quot;qrc:/icons/buttons/add.png&quot; height=&quot;22&quot; width=&quot;22&quot;/&gt; button to introduce a new dosage specification.&lt;br/&gt;
                                The first dosage can be considered either at steady state or not. Recent dosage changes can be specified by adding new dosages.&lt;br/&gt;
                                &lt;i&gt;Typical patient percentiles&lt;/i&gt; are then computed, which show the range of likely concentration profiles&lt;br/&gt;
                                predicted under the defined dosage history in a typical patient.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="33"/>
        <source>This tab is to specify the patient&apos;s individual covariates. &lt;br/&gt;
                               Depending on the model selected, various covariates are assumed to influence the pharmacokinetic parameters.&lt;br/&gt;
                               The &lt;i&gt;default&lt;/i&gt; column contains default covariate values, and the &lt;i&gt;current&lt;/i&gt; column contains values specified at present.&lt;br/&gt;
                               Note that age is automatically calculated from the birthdate and cannot be modified here.&lt;br/&gt;
                               Sex is as well derived from the information entered in the patient panel.&lt;br/&gt;
                               Covariate values can change over time time if specified sequentially at different dates.&lt;br/&gt;
                               &lt;i&gt;Individual prior percentiles&lt;/i&gt; will be computed, showing the predicted concentration profile taking into account the covariate values.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="41"/>
        <source>This tab is to enter one or several concentration measurement results.&lt;br/&gt;
                                Use the &lt;img src=&quot;qrc:/icons/buttons/add.png&quot; height=&quot;22&quot; width=&quot;22&quot;/&gt; button to add a new measurement result. There is no limitation in the number of measurements.&lt;br/&gt;
                                &lt;i&gt; Individual posterior percentiles&lt;/i&gt; will then indicate the most likely prediction range expected for further measurements in this specific patient.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="45"/>
        <source>This tab is to specify concentration targets for the dosage adjustment engine to suggest a dose adaptation.&lt;br/&gt;
                               Multiple targets can be defined, in which case all of them must be satisfied simultaneously by the adjustment proposed.&lt;br/&gt;
                               Targets have default values that can be overridden to specify individual concentration levels aimed to in this patient.&lt;br/&gt;
                               It is possible to enter manually a dosage adjustment different from the adaptations automatically proposed.&lt;br/&gt;
                               The starting time of the dosage adjustment can be changed as well, which will trigger a new proposition.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="51"/>
        <source>This tab shows one or several adjustments proposed, which best fit the targets previously defined.&lt;br/&gt;
                               Clicking on a given adjustment will show its corresponding prediction curve.&lt;br/&gt;
                               Clicking on the column entitled &lt;i&gt;i&lt;/i&gt; will show the target values.&lt;br/&gt;
                               The adjustment to apply to the patient&apos;s dosage can be selected by pressing on the &lt;img src=&quot;qrc:/icons/buttons/check.png&quot; height=&quot;22&quot; width=&quot;22&quot;/&gt; button.&lt;br/&gt;
                               This adjustment can still be edited and further modified at the bottom of the panel, while observing the resulting prediction of the concentration curve</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="57"/>
        <source>The validation tab allows to add text comments that are to be written onto the report.&lt;br/&gt;
                               Predictons and percentiles to represent on the report can also be selected here.&lt;br/&gt;
                               Once the choice is made, pressing the &lt;i&gt;Validate&lt;/i&gt; button will open the final report panel.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="61"/>
        <source>This tab is to show the report for proofreading, and to export it into a PDF file.&lt;br&gt;
                               Modifications of the report just require jumping back to any previous panel to edit the corresponding information,&lt;br/&gt;
                               and to validate the revised report again in this tab.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="68"/>
        <source>Select here the patient for whom concentration results are to be clinically interpreted.&lt;br/&gt;
                               In particular, enter the birthdate and gender in this panel for using age and sex as pharmacokinetic covariates.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="70"/>
        <source>The birthdate is needed to compute the age (or the postnatal age) required in certain pharmacokinetic models.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="71"/>
        <source>The gender is needed by certain pharmacokinetic models that include sex as covariate.&lt;br/&gt;
                               It can be entered or modified only here.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="76"/>
        <source>Choose the active substance of the monitored drug</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="77"/>
        <source>The &lt;i&gt;domain&lt;/i&gt; indicate the type of patients for whom the model is appropriate.&lt;br/&gt;
                                 If more than one model is available, choose the one that best corresponds to the patient.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="79"/>
        <source>The &lt;i&gt;study&lt;/i&gt; indicates the source publication from which the model has been derived.&lt;br/&gt;
                                 If more than one model is available, choose the one that best corresponds to the patient.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="84"/>
        <source>Specify a new dosage.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="85"/>
        <source>Edit this dosage specification.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="86"/>
        <source>Remove this dosage specification.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="87"/>
        <source>This list shows the dosage history.&lt;br/&gt;
                                 A new dosage can be added by clicking on the &lt;img src=&quot;qrc:/icons/buttons/add.png&quot; height=&quot;22&quot; width=&quot;22&quot;/&gt; button.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="89"/>
        <location filename="../qml/controls/ToolTips.qml" line="103"/>
        <source>Starting date for this dosage</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="90"/>
        <location filename="../qml/controls/ToolTips.qml" line="104"/>
        <source>Ending date for this dosage</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="91"/>
        <location filename="../qml/controls/ToolTips.qml" line="98"/>
        <source>Unitary dose (with its unit)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="92"/>
        <location filename="../qml/controls/ToolTips.qml" line="99"/>
        <source>Dosing interval (time between two doses)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="93"/>
        <source>If the dose is given by intravenous infusion,&lt;br/&gt; enter here the infusion duration</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="97"/>
        <source>Indicate here whether the dosage starts at a specific time or is considered at steady state (introduced long ago).</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="100"/>
        <location filename="../qml/controls/ToolTips.qml" line="201"/>
        <source>Route of administration (bolus intravenous injection, intravenous infusion or extravascular administration</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="101"/>
        <location filename="../qml/controls/ToolTips.qml" line="189"/>
        <location filename="../qml/controls/ToolTips.qml" line="204"/>
        <source>Infusion duration, for intravenous infusions</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="102"/>
        <source>Date of last dose administration</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="108"/>
        <source>This list contains the covariates used by the drug pharmacokinetic model.&lt;br/&gt;
                                 Default values might be kept if the corresponding information about the patient is missing.&lt;br/&gt;</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="110"/>
        <source>This list shows the modifications of specific covariates over time.&lt;br/&gt;
                                 Multiple modifications can be introduced, each of them applying since the date entered.&lt;br/&gt;
                                 For certain covariates, levels will be automatically interpolated between two modifications.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="113"/>
        <source>Name of the covariate</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="114"/>
        <source>Default value of the covariate, as defined in the drug model.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="115"/>
        <source>The current value reflects the covariate level from the indicated time onwards.&lt;br/&gt;
                                 Previous values can be entered or modified as well for the covariates.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="117"/>
        <source>Value of the covariate at the specified date</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="118"/>
        <source>Date at which the covariate value is observed.&lt;br/&gt;
                                 Depending on the drug model, either the value is applied constantly from that specific time onwards,&lt;br/&gt;
                                 or levels are interpolated linearly between pairs of observed value.&lt;br/&gt;
                                 If only a single value is given for a covariate, then it is applied throughout time.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="122"/>
        <source>Add a patient value for the selected covariate.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="126"/>
        <source>Type of covariate</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="127"/>
        <source>Value of the covariate</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="128"/>
        <source>Correspnding date of observation for the covariate</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="132"/>
        <source>List of concentration measurement values</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="133"/>
        <location filename="../qml/controls/ToolTips.qml" line="144"/>
        <source>Id of the sample (not used in computation)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="134"/>
        <source>Measured concentration value</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="135"/>
        <location filename="../qml/controls/ToolTips.qml" line="146"/>
        <source>Date of sampling</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="136"/>
        <location filename="../qml/controls/ToolTips.qml" line="147"/>
        <source>Date sample entry in the lab (not used in computation)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="137"/>
        <source>Add a new concentration measurement value</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="138"/>
        <source>Modify the selected concentration value</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="139"/>
        <source>Remove the selected concentration measurement</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="140"/>
        <source>Enable/Disable the measurement</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="145"/>
        <source>Measured concentration value </source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="151"/>
        <source>List of targets used for dosage adjustment.&lt;br/&gt;
                                 Initial default target values are defined in the drug model.&lt;br/&gt;
                                 These targets can be modified, removed or complemented if the patient requires different values.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="154"/>
        <source>Type of target, defined as a pharmacokinetic quantity</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="155"/>
        <source>Minimum acceptable value for the target, if it exists</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="156"/>
        <source>Optimal value for the target.&lt;br/&gt; The adjustment score will be maximized according to closeness to this value.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="157"/>
        <source>Maximum acceptable value for the target, if it exists</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="158"/>
        <source>Add another target. Be aware that all targets will have to be met simultaneously&lt;br/&gt;
                                 to propose an adjustment. Overconstraint may end up with no propositions at all.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="160"/>
        <source>Edit the selected target</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="161"/>
        <source>Remove the selected target</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="165"/>
        <source>Type of target, defined as a pharmacokinetic quantity </source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="166"/>
        <source>Concentrations</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="167"/>
        <source>Minimum acceptable value for the target</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="168"/>
        <source>Maximum acceptable value for the target</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="169"/>
        <location filename="../qml/controls/ToolTips.qml" line="173"/>
        <source>Optimal value for the target</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="170"/>
        <source>Times</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="171"/>
        <source>Minimum acceptable value for the target </source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="172"/>
        <source>Maximum acceptable value for the target </source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="174"/>
        <source>Minimum inhibitory concentration</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="178"/>
        <source>Select the proposed adjustment and apply it in the patient</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="179"/>
        <source>Add a manual adjustment</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="180"/>
        <source>Modify the selected adjustment</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="181"/>
        <source>Remove the selected adjustment</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="182"/>
        <source>List of suggested dosage adjustments.&lt;br/&gt;
                                                             Every adjustment fits within the targets limits.&lt;br/&gt;
                                                             The adjustments are sorted according to closeness to the targets.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="185"/>
        <location filename="../qml/controls/ToolTips.qml" line="199"/>
        <source>Starting date for the adjusted dosage</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="186"/>
        <location filename="../qml/controls/ToolTips.qml" line="200"/>
        <source>Ending date of for the adjusted dosage</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="187"/>
        <location filename="../qml/controls/ToolTips.qml" line="202"/>
        <source>Unitary dose for the adjusted dosage (with its unit)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="188"/>
        <location filename="../qml/controls/ToolTips.qml" line="203"/>
        <source>Dosing interval for the adjusted dosage</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="190"/>
        <source>Passing the cursor over this field will show the targets values and their score.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="191"/>
        <source>Adjustment selected among suggestions or edited manually</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="192"/>
        <source>Time at which the dosage adjustment starts</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="193"/>
        <source>List of selected or edited adjustments</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="194"/>
        <source>Shall Tucuxi try to add a loading dose?</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="195"/>
        <source>Shall Tucuxi try to add a rest period?</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="208"/>
        <source>Typical patient, prior and posterior values of each pharmacokinetic parameter</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="209"/>
        <source>Pk  parameter values for a typical patient</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="210"/>
        <source>&lt;i&gt;A priori&lt;/i&gt; parameter values computed based on the patient&apos;s individual covariates</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="211"/>
        <source>Bayesian maximum likelihood &lt;i&gt;a posteriori&lt;/i&gt; parameter values, &lt;br/&gt;
                                 computed based on both the patient&apos;s covariates and his/her measured concentrations</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="213"/>
        <source>Press on this button to validate the clinical interpretation</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="214"/>
        <source>Comment about the &lt;i&gt;expectedness&lt;/i&gt; of observed concentration measurements &lt;br/&gt;
                                 with regard to the current drug dosage and patient&apos;s characteristics (refer to &lt;i&gt;a priori&lt;/i&gt; concentration percentiles)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="216"/>
        <source>Comment about the &lt;i&gt;suitability&lt;/i&gt; of concentration exposure under the current dosage &lt;br/&gt;
                                 with respect to the defined targets (compare &lt;i&gt;a posteriori&lt;/i&gt; concentration curves with therapeutic targets)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="218"/>
        <source>Comment about the proposed dosage adjustment and its predicted effect on target attainment &lt;br/&gt;
                                 compare &lt;i&gt;a posteriori&lt;/i&gt; concentration curves after adjustment with therapeutic targets)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="220"/>
        <source>Comment about suggestions to repeat monitoring</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="221"/>
        <source>Express any warning that applies to this interpretation</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="246"/>
        <source>Display the &lt;i&gt;typical patient&lt;/i&gt; prediction for a typical patient</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="247"/>
        <source>Display the &lt;i&gt;typical patient&lt;/i&gt; percentiles for typical patients</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="248"/>
        <source>Display the &lt;I&gt;a priori&lt;/i&gt; prediction for the current patient</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="249"/>
        <source>Display the &lt;I&gt;a priori&lt;/i&gt; percentiles for patients similar to the current one</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="250"/>
        <source>Display the &lt;i&gt;a posteriori&lt;/i&gt; prediction for the current patient</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="251"/>
        <source>Display the &lt;i&gt;a posteriori&lt;/i&gt; percentiles for further measurements in this patient</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="252"/>
        <source>Display &lt;i&gt;a posteriori&lt;/i&gt; predictions resulting from dosage adjustments</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="253"/>
        <source>Highlight the &lt;i&gt;a posteriori&lt;/i&gt; prediction resulting from the suggested dosage adjustment</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="254"/>
        <source>Display the measures on the graph</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="255"/>
        <source>Display the targets on the graph</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="256"/>
        <source>Display the current time on the graph, thanks to a vertical line</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="257"/>
        <source>Display covariate changes on the X-axis</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="258"/>
        <source>Display annotations when the mouse is on the graph</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="262"/>
        <source>List of information that could not be casted from the data sent by the institutional database.&lt;br/&gt;
                                                  Modify the ambiguous values above and check the validity of all data shown. Once this is done, &lt;br/&gt;
                                                  press on the check button &lt;img src=&quot;qrc:/icons/buttons/check.png&quot; height=&quot;22&quot; width=&quot;22&quot;/&gt; to launch Tucuxi.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="265"/>
        <source>Field containing an ambiguous value</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="266"/>
        <source>Value (string) found in the pending request</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="267"/>
        <source>comment from Tucuxi about how the value was handled</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../qml/controls/ToolTips.qml" line="268"/>
        <source>Press here to let Tucuxi know that you handled this ambiguous value</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>Tucuxi::Gui::GuiUtils::ChartDataController</name>
    <message>
        <location filename="../src/chartdatacontroller.cpp" line="418"/>
        <source>Calculation timedout for Population Percentiles</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/chartdatacontroller.cpp" line="424"/>
        <source>Calculation timedout for Apriori Percentiles</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/chartdatacontroller.cpp" line="430"/>
        <source>Calculation timedout for Aposteriori Percentiles</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/chartdatacontroller.cpp" line="436"/>
        <source>Calculation timedout for adjustment Percentiles</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/chartdatacontroller.cpp" line="443"/>
        <source>Toggling percentiles of type: %1</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>Tucuxi::Gui::GuiUtils::DrugTabController</name>
    <message>
        <location filename="../src/controllers/drugtabcontroller.cpp" line="33"/>
        <source>No drug selected</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>Tucuxi::Gui::GuiUtils::InterpretationController</name>
    <message>
        <location filename="../src/controllers/interpretationcontroller.cpp" line="458"/>
        <location filename="../src/controllers/interpretationcontroller.cpp" line="2119"/>
        <source>Be careful</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/controllers/interpretationcontroller.cpp" line="459"/>
        <source>Are you sure you want to leave? You will loose your current treatment analysis</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/controllers/interpretationcontroller.cpp" line="493"/>
        <source>No drug selected</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/controllers/interpretationcontroller.cpp" line="761"/>
        <source>Error</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/controllers/interpretationcontroller.cpp" line="762"/>
        <source>There is no drug model compatible with the current interpretation request. Tucuxi detected this active substance Id: %1. Maybe the elimination is not compatible.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/controllers/interpretationcontroller.cpp" line="1982"/>
        <source>Save Request File</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/controllers/interpretationcontroller.cpp" line="1982"/>
        <source>Tucuxi Interpretation File (*.tui)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/controllers/interpretationcontroller.cpp" line="2050"/>
        <source>Save Stats File</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/controllers/interpretationcontroller.cpp" line="2050"/>
        <source>CSV (*.csv)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/controllers/interpretationcontroller.cpp" line="2120"/>
        <source>Are you sure you want to remove the patient? You will loose your current treatment analysis</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/controllers/interpretationcontroller.cpp" line="2474"/>
        <source>Save Graph</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/controllers/interpretationcontroller.cpp" line="2474"/>
        <source>Image (*.png)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/controllers/interpretationcontroller.cpp" line="2602"/>
        <source>Save Data</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/controllers/interpretationcontroller.cpp" line="2602"/>
        <source>tqf File (*.tqf)</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>Tucuxi::Gui::GuiUtils::MainWindowController</name>
    <message>
        <location filename="../src/mainwindowcontroller.cpp" line="289"/>
        <source>Error</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/mainwindowcontroller.cpp" line="410"/>
        <source>Open Interpretation File</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/mainwindowcontroller.cpp" line="412"/>
        <source>Tucuxi Interpretation File (*.tui)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/mainwindowcontroller.cpp" line="459"/>
        <source>Open Request File</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/mainwindowcontroller.cpp" line="459"/>
        <source>XML Request File (*.xml)</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>Tucuxi::Gui::GuiUtils::StartupScreen</name>
    <message>
        <location filename="../src/startupscreen.cpp" line="116"/>
        <source>Do you agree with the above restrictions?</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/startupscreen.cpp" line="119"/>
        <source>Yes</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/startupscreen.cpp" line="120"/>
        <source>No</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>Tucuxi::Gui::GuiUtils::ValidateDrugDialog</name>
    <message>
        <location filename="../src/widgets/validatedrugdialog.cpp" line="41"/>
        <source>OK!</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/widgets/validatedrugdialog.cpp" line="42"/>
        <source>Failed.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/widgets/validatedrugdialog.cpp" line="46"/>
        <source>Step 1: Verifying the drug version, structure and header...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/widgets/validatedrugdialog.cpp" line="47"/>
        <source>
The parser returned the following error:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/widgets/validatedrugdialog.cpp" line="51"/>
        <source>Step 2: Extracting the data and building the drug...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/widgets/validatedrugdialog.cpp" line="52"/>
        <source>
The builder returned the following error:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/widgets/validatedrugdialog.cpp" line="56"/>
        <source>Step 3: Validating the data and checking the model...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/widgets/validatedrugdialog.cpp" line="58"/>
        <source>
The validator returned the following error:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/widgets/validatedrugdialog.cpp" line="61"/>
        <source>The drug is valid!</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/widgets/validatedrugdialog.cpp" line="63"/>
        <source>The drug file is well formed but contains incomplete or unknown data.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/widgets/validatedrugdialog.cpp" line="64"/>
        <source>The drug is invalid.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/widgets/validatedrugdialog.cpp" line="85"/>
        <source>Select a drug</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/widgets/validatedrugdialog.cpp" line="85"/>
        <source>Tucuxi Drug Description files (*.tdd)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/widgets/validatedrugdialog.cpp" line="89"/>
        <source>Validate a drug</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/widgets/validatedrugdialog.cpp" line="176"/>
        <source>Please select a file.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/widgets/validatedrugdialog.cpp" line="183"/>
        <source>The file &apos;%1&apos; does not exist.</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>ValidateDrugDialog</name>
    <message>
        <location filename="../src/widgets/validatedrugdialog.ui" line="14"/>
        <source>Dialog</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/widgets/validatedrugdialog.ui" line="22"/>
        <source>Revalidate</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/widgets/validatedrugdialog.ui" line="29"/>
        <source>Browse...</source>
        <translation type="unfinished"></translation>
    </message>
</context>
</TS>
