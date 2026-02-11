/* UMANS: Unified Microscopic Agent Navigation Simulator
** MIT License
** Copyright (C) 2018-2020  Centre Inria de l'Université de Rennes - Rainbow - Julien Pettré
**
** Permission is hereby granted, free of charge, to any person obtaining
** a copy of this software and associated documentation files (the
** "Software"), to deal in the Software without restriction, including
** without limitation the rights to use, copy, modify, merge, publish,
** distribute, sublicense, and/or sell copies of the Software, and to
** permit persons to whom the Software is furnished to do so, subject
** to the following conditions:
**
** The above copyright notice and this permission notice shall be
** included in all copies or substantial portions of the Software.
**
** THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
** EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES
** OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
** NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE
** LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN
** ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
** CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
**
** Contact: crowd_group@inria.fr
** Website: https://project.inria.fr/crowdscience/
** See the file AUTHORS.md for a list of all contributors.
*/

#include "ConfigurationDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QLabel>
#include <QFileDialog>
#include <QSettings>
#include <QApplication>
#include <QDir>

ConfigurationDialog::ConfigurationDialog(QWidget *parent)
    : QDialog(parent)
{
    setupUI();
    loadSettings();
}

ConfigurationDialog::~ConfigurationDialog()
{
}

void ConfigurationDialog::setupUI()
{
    setWindowTitle("Configuration UMANS");
    setMinimumWidth(500);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    // Group: Performance
    QGroupBox* groupPerformance = new QGroupBox("Performance", this);
    QFormLayout* layoutPerformance = new QFormLayout(groupPerformance);

    spinThreads = new QSpinBox(this);
    spinThreads->setMinimum(1);
    spinThreads->setMaximum(16);
    spinThreads->setValue(DEFAULT_THREADS);
    spinThreads->setToolTip("Nombre de threads parallèles à utiliser pour la simulation");
    layoutPerformance->addRow("Nombre de threads:", spinThreads);

    spinTimeStep = new QDoubleSpinBox(this);
    spinTimeStep->setMinimum(0.01);
    spinTimeStep->setMaximum(1.0);
    spinTimeStep->setSingleStep(0.01);
    spinTimeStep->setDecimals(2);
    spinTimeStep->setValue(DEFAULT_TIMESTEP);
    spinTimeStep->setToolTip("Pas de temps de la simulation (en secondes)");
    layoutPerformance->addRow("Pas de temps (s):", spinTimeStep);

    comboPolicy = new QComboBox(this);
    comboPolicy->setToolTip("Policy de navigation utilisée par défaut pour les nouveaux agents");
    layoutPerformance->addRow("Policy par défaut:", comboPolicy);
    loadPolicies();

    mainLayout->addWidget(groupPerformance);

    // Group: Output
    QGroupBox* groupOutput = new QGroupBox("Sortie de données", this);
    QVBoxLayout* layoutOutput = new QVBoxLayout(groupOutput);

    checkAutoSave = new QCheckBox("Activer la sauvegarde automatique", this);
    checkAutoSave->setChecked(DEFAULT_AUTOSAVE);
    checkAutoSave->setToolTip("Active/désactive la sauvegarde automatique des trajectoires");
    layoutOutput->addWidget(checkAutoSave);

    checkScenarioSubfolder = new QCheckBox("Créer un sous-dossier par scénario", this);
    checkScenarioSubfolder->setChecked(DEFAULT_SCENARIO_SUBFOLDER);
    checkScenarioSubfolder->setToolTip("Si activé, les CSV sont écrits dans outputFolder/<scenarioName>/... (recommandé si vous changez souvent de scénario)");
    layoutOutput->addWidget(checkScenarioSubfolder);

    QHBoxLayout* layoutFolder = new QHBoxLayout();
    QLabel* labelFolder = new QLabel("Dossier de sortie:", this);
    editOutputFolder = new QLineEdit(this);
    editOutputFolder->setToolTip("Dossier où seront sauvegardés les fichiers CSV");
    btnBrowseFolder = new QPushButton("Parcourir...", this);
    layoutFolder->addWidget(labelFolder);
    layoutFolder->addWidget(editOutputFolder);
    layoutFolder->addWidget(btnBrowseFolder);
    layoutOutput->addLayout(layoutFolder);

    QFormLayout* layoutFormat = new QFormLayout();
    comboOutputFormat = new QComboBox(this);
    comboOutputFormat->addItem("Format simple", "simple");
    comboOutputFormat->addItem("Format complexe", "complex");
    comboOutputFormat->setToolTip("Format des fichiers CSV de sortie");
    layoutFormat->addRow("Format CSV:", comboOutputFormat);
    layoutOutput->addLayout(layoutFormat);

    mainLayout->addWidget(groupOutput);

    // Buttons
    QHBoxLayout* layoutButtons = new QHBoxLayout();
    layoutButtons->addStretch();
    btnOk = new QPushButton("OK", this);
    btnCancel = new QPushButton("Annuler", this);
    layoutButtons->addWidget(btnOk);
    layoutButtons->addWidget(btnCancel);

    mainLayout->addLayout(layoutButtons);

    // Connections
    connect(btnOk, &QPushButton::clicked, this, &ConfigurationDialog::onAccept);
    connect(btnCancel, &QPushButton::clicked, this, &ConfigurationDialog::onReject);
    connect(btnBrowseFolder, &QPushButton::clicked, this, &ConfigurationDialog::onBrowseOutputFolder);
}

void ConfigurationDialog::loadSettings()
{
    QSettings settings("UMANS", "GUI");
    
    spinThreads->setValue(settings.value("threads", DEFAULT_THREADS).toInt());
    spinTimeStep->setValue(settings.value("timeStep", DEFAULT_TIMESTEP).toDouble());
    checkAutoSave->setChecked(settings.value("autoSave", DEFAULT_AUTOSAVE).toBool());
    editOutputFolder->setText(settings.value("outputFolder", "").toString());
    checkScenarioSubfolder->setChecked(settings.value("outputSubfolderPerScenario", DEFAULT_SCENARIO_SUBFOLDER).toBool());
    
    QString format = settings.value("outputFormat", "simple").toString();
    int index = comboOutputFormat->findData(format);
    if (index >= 0)
        comboOutputFormat->setCurrentIndex(index);

    QString policy = settings.value("defaultPolicy", "").toString();
    index = comboPolicy->findText(policy);
    if (index >= 0)
        comboPolicy->setCurrentIndex(index);
}

void ConfigurationDialog::saveSettings()
{
    QSettings settings("UMANS", "GUI");
    
    settings.setValue("threads", spinThreads->value());
    settings.setValue("timeStep", spinTimeStep->value());
    settings.setValue("autoSave", checkAutoSave->isChecked());
    settings.setValue("outputFolder", editOutputFolder->text());
    settings.setValue("outputSubfolderPerScenario", checkScenarioSubfolder->isChecked());
    settings.setValue("outputFormat", comboOutputFormat->currentData().toString());
    settings.setValue("defaultPolicy", comboPolicy->currentText());
}

void ConfigurationDialog::onAccept()
{
    saveSettings();
    accept();
}

void ConfigurationDialog::onReject()
{
    reject();
}

void ConfigurationDialog::onBrowseOutputFolder()
{
    QString folder = QFileDialog::getExistingDirectory(
        this,
        "Sélectionner le dossier de sortie",
        editOutputFolder->text(),
        QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks
    );
    
    if (!folder.isEmpty())
    {
        editOutputFolder->setText(folder);
    }
}

int ConfigurationDialog::getNumberOfThreads() const
{
    return spinThreads->value();
}

double ConfigurationDialog::getTimeStep() const
{
    return spinTimeStep->value();
}

bool ConfigurationDialog::getAutoSaveEnabled() const
{
    return checkAutoSave->isChecked();
}

QString ConfigurationDialog::getDefaultOutputFolder() const
{
    return editOutputFolder->text();
}

QString ConfigurationDialog::getOutputFormat() const
{
    return comboOutputFormat->currentData().toString();
}

QString ConfigurationDialog::getDefaultPolicy() const
{
    return comboPolicy->currentText();
}

void ConfigurationDialog::loadPolicies()
{
    comboPolicy->clear();

    // Chemins possibles pour le répertoire des policies
    QStringList policiesPaths = {
        "./policies",
        "examples/policies",
        "../examples/policies",
        "../../examples/policies"
    };

    QDir policiesDir;
    bool found = false;

    for (const QString& path : policiesPaths)
    {
        policiesDir.setPath(path);
        if (policiesDir.exists())
        {
            found = true;
            break;
        }
    }

    if (found)
    {
        // Filtre pour les fichiers XML
        QStringList filters;
        filters << "*.xml";
        policiesDir.setNameFilters(filters);

        // Récupère la liste des fichiers XML
        QStringList xmlFiles = policiesDir.entryList(QDir::Files);

        // Ajoute les policies au combo box (sans extension .xml)
        for (const QString& file : xmlFiles)
        {
            QString policyName = file.mid(0, file.length() - 4); // Enlève ".xml"
            comboPolicy->addItem(policyName);
        }
    }
}
