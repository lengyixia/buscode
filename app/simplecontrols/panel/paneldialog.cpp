#include "paneldialog.h"
#include "ui_paneldialog.h"
#include "dbobjselectdialog.h"
#include <QMessageBox>
#include "databasemanager.h"

#define SHOWCOLUM 2
#define MAXCOLUMWIDHT 400
#define MINCOLUMWIDHT 300

PanelDialog::PanelDialog(const Channel &chn,QWidget *parent) :
    QDialog(parent),
    ui(new Ui::PanelDialog),
    m_channel(chn)
{
    ui->setupUi(this);

    QFont font;
    font.setPixelSize(16);
    qApp->setFont(font);

    for(int i=0;i<SHOWCOLUM;i++)
    {
       QWidget* wid=new QWidget;
       wid->setSizePolicy(QSizePolicy::Policy::Maximum,QSizePolicy::Policy::Preferred);
       wid->setMaximumWidth(MAXCOLUMWIDHT);
       QVBoxLayout* vlay=new QVBoxLayout;
       wid->setLayout(vlay);
       vlay->addStretch();
       vlay->setAlignment(Qt::AlignLeft);
       ui->horizontalLayout_3->setAlignment(Qt::AlignLeft);
       ui->horizontalLayout_3->addWidget(wid,1);
       m_widgets.append(wid);
    }
    //fillConfig();
    setWindowFlag(Qt::WindowMinMaxButtonsHint);
    ui->panelScrollAera->ensureWidgetVisible(ui->panelAera);
    ui->panelAera->setStyleSheet("background-color:rgb(240,240,240);");
}

PanelDialog::~PanelDialog()
{
    delete ui;
}

void PanelDialog::resizeEvent(QResizeEvent *event)
{
    return QDialog::resizeEvent(event);
}

void PanelDialog::on_addSignalButton_clicked()
{
//    Q_ASSERT(m_channel.type == Channel::CanChannel);
//    if(!m_dbcSigSelDialog)
//    {
//        m_dbcSigSelDialog = new DbcSignalSelectDialog(m_channel,this);
//    }
//    if(!m_dbcSigSelDialog->customExec()) return;

//    QStringList sigNameList;
//    QList<quint32> msgdbcKeyList;
//    if(!m_dbcSigSelDialog->getSelectSignal(sigNameList, msgdbcKeyList)) return;

//    for(int i =0;i<sigNameList.size();++i)
//    {
//        if(m_formTable.contains(sigNameList[i]))
//        {
//            QMessageBox::warning(this, tr("Exist Already"), tr("Signal Has Already Existed In The Panel!!!"));
//            return;
//        }
//    }

//    QList<QStringList> valueDescriptionList;

//    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(m_channel.name);
//    Q_ASSERT(network);
//    for(int i =0;i<sigNameList.size();++i)
//    {
//        auto sig = network->findSignalByName(sigNameList.at(i));
//        if(!sig) return;
//        QString unit_1 = sig->unit;
//        QStringList sl = sig->getValueDescriptionTextAll();
//        double defaultValue = sig->rawToPhysicalValue(defaultValue);
//        QString defaultText;
//        if (sl.empty())
//        {
//            sl.append(QString("%1").arg(QString::number(defaultValue, 'f', 6)));
//        }
//        else
//        {

//            defaultText = sig->getValueDescriptionText(defaultValue);
//        }

//        valueDescriptionList.append(sl);
//        double minValue = sig->minimumPhysicalValue;
//        double maxValue = sig->maximumPhysicalValue;

//    }


//    //添加控件
//    PanelSignalForm *sigForm = nullptr;
//    for (int i = 0; i < valueDescriptionList.size(); i++)
//    {
//        if (valueDescriptionList[i].size() == 1)
//        {
//            sigForm = new PanelSignalForm(SignalContinuous, SignalInfo({frameName, sigNameList[i], valueDescriptionList[i], unit_1, minValue, maxValue}), this, nullptr, "", QString("%1").arg(QString::number(defaultValue, 'f', 6)));
//        }
//        else
//        {
//            sigForm = new PanelSignalForm(SignalDiscrete, SignalInfo({frameName, sigNameList[i], valueDescriptionList[i], unit_1, minValue, maxValue}), this, nullptr, "", QString("%1").arg(defaultValue), defaultText);
//        }

//        connect(sigForm, &PanelSignalForm::sigValueChanged, this, &PanelDialog::UpdateSigValue);
//        addItem(sigForm);

//        // where to delete TODO
//        m_formTable.insert(sigNameList[i], QSharedPointer<PanelSignalForm>(sigForm));
//    }
}
