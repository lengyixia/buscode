#include "linscheduledialog.h"
#include "ui_linscheduledialog.h"
#include "linperiodicmessage.h"
#include "databasemanager.h"
#include <QHeaderView>

LinScheduleDialog::LinScheduleDialog(const QString &chnName,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::LinScheduleDialog)
    , m_chnName(chnName)
{
    ui->setupUi(this);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    ui->treeWidget->header()->setSectionResizeMode(QHeaderView::ResizeToContents);
    addPeriodicMessageFromDb();

    connect(ui->treeWidget,&QTreeWidget::itemClicked,this,&LinScheduleDialog::onTreeWidgetItemClicked);
}


LinScheduleDialog::~LinScheduleDialog()
{
    delete ui;
    qDeleteAll(m_linperiodicMsgs);
}

void LinScheduleDialog::setActive(bool active)
{
    for(auto *msg : m_linperiodicMsgs)
    {
        msg->setActive(active);
    }

    //disable，enable同步 （by jyq）
    setAllMessagesEnable(active);
}

void LinScheduleDialog::startAll()
{
    on_enableBtn_clicked();
}

void LinScheduleDialog::onTreeWidgetItemClicked(QTreeWidgetItem *item, int column)
{
    //只处理子项的第三列（enable）点击事件
    if(column != 3) return;
    if(!item->parent()) return;

    int idx = m_cItemToIndexMap[item];
    m_linperiodicMsgs[idx]->setEnable(item->checkState(3)==Qt::Checked);
}

void LinScheduleDialog::on_enableBtn_clicked()
{
    setAllMessagesEnable(true);
}

void LinScheduleDialog::on_disableBtn_clicked()
{
    setAllMessagesEnable(false);
}

void LinScheduleDialog::addPeriodicMessageFromDb()
{
    auto network = AppSingleton<DataBaseManager>::instance().getLdfNetwork(m_chnName);
    if(!network) return;

    auto scheduleTables = network->scheduleTables();
    for(int i =0;i<scheduleTables.size();++i)
    {
        //创建父项
        QTreeWidgetItem *pItem = new QTreeWidgetItem(ui->treeWidget);
        pItem->setText(0,scheduleTables[i]->name());
        pItem->setText(1,QString::number(i));
        ui->treeWidget->addTopLevelItem(pItem);

        auto commandInfos = scheduleTables[i]->commandInfos();
        for(int j = 0;j<commandInfos.size();++j)
        {
            QString name = commandInfos[j].name;
            auto *frame = network->getFrameByName(name);

            QString tableSlot;
            int index = j;
            quint8 id = 0;
            QString type;
            int delay = commandInfos[j].slotTime;

            if(!frame)
            {
                auto eventTriggerFrame = network->getEventTriggeredFrameByName(name);
                if(!eventTriggerFrame) continue;
                tableSlot = eventTriggerFrame->name();
                id = eventTriggerFrame->id();
                type = "EventTriggeredFrame";
            }
            else
            {
                tableSlot = frame->name();
                id = frame->id();
                type = "UnconditionalFrame";
            }

            //创建子项
            QTreeWidgetItem *cItem = new QTreeWidgetItem(pItem);
            cItem->setFlags(cItem->flags() | Qt::ItemIsUserCheckable);
            cItem->setText(0,tableSlot);
            cItem->setText(1,QString::number(index));
            cItem->setText(2,QString("0x%1").arg(id,2,16,QChar('0')));
            cItem->setCheckState(3,Qt::Unchecked);
            cItem->setText(4,type);
            cItem->setText(5,QString::number(delay));
            pItem->addChild(cItem);

            //添加消息
            m_linperiodicMsgs.append(new LinPeriodicMessage(true,id,m_chnName,false,delay,0,QByteArray()));

            //记录映射
            m_cItemToIndexMap.insert(cItem,m_linperiodicMsgs.size()-1);
        }
    }
    ui->treeWidget->expandAll();
}

void LinScheduleDialog::setAllMessagesEnable(bool enable)
{
    //设置checked
    for(auto it = m_cItemToIndexMap.cbegin();it!=m_cItemToIndexMap.cend();++it)
    {
        it.key()->setCheckState(3,enable?Qt::Checked:Qt::Unchecked);
    }

    //设置enable
    for(int i =0;i<m_linperiodicMsgs.size();++i)
    {
        m_linperiodicMsgs[i]->setEnable(enable);
    }
}
