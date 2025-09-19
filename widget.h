#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget> // 这个必须放前面

#include <QImage>
#include <QLabel>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QPushButton>
#include <QClipboard>
#include <QMimeData>
#include <QString>
#include <QKeyEvent>
#include <QProcess>
#include <QApplication>
#include <QSize>
#include <QScreen>
#include <QFileInfo>
#include <QScrollBar>
#include <QMessageBox>
#include <cmath>



#define MIN(x, y)			((x) < (y) ? (x) : (y))
#define MAX(x, y)			((x) > (y) ? (x) : (y))
#define LIMIT(x, min, max)	(MIN(MAX(x, min), max))

#define MODE_SET			0
#define MODE_CHANGE			1

#define DISPLAY_NONE		0
#define DISPLAY_IMG			1
#define DISPLAY_TXT			2


#define kv_A			4
#define kv_B			5
#define kv_C			6
#define kv_D			7
#define kv_E			8
#define kv_F			9
#define kv_G			10
#define kv_H			11
#define kv_I			12
#define kv_J			13
#define kv_K			14
#define kv_L			15
#define kv_M			16
#define kv_N			17
#define kv_O			18
#define kv_P			19
#define kv_Q			20
#define kv_R			21
#define kv_S			22
#define kv_T			23
#define kv_U			24
#define kv_V			25
#define kv_W			26
#define kv_X			27
#define kv_Y			28
#define kv_Z			29

#define kv_orig_1		30
#define kv_orig_2		31
#define kv_orig_3		32
#define kv_orig_4		33
#define kv_orig_5		34
#define kv_orig_6		35
#define kv_orig_7		36
#define kv_orig_8		37
#define kv_orig_9		38
#define kv_orig_0		39

#define kv_esc			41
#define kv_space		44
#define kv_right		79
#define kv_left			80
#define kv_down			81
#define kv_up			82

#define kv_wheel_up     240
#define kv_wheel_down   241
#define kv_mouse_l      246
#define kv_mouse_m      247
#define kv_mouse_r      248


namespace Ui {
class Widget;
}

class Widget : public QWidget
{
    Q_OBJECT
    
public:
    explicit Widget(QWidget *parent = 0);
    ~Widget();
    
    QString Title = "PinBrd", title = "pinBrd", Version = "V0.6.0"; // 标题名称和版本
    QString HelpStr = "键鼠操作:\n"
                        "Ctrl+H		Help	帮助\n"
                        "B		Border	边框\n"
                        "F		Fit	尺寸自适应\n"
                        "Ctrl+F		Fit	尺寸自适应 无轮廓\n"
                        "N		New	打开新进程\n"
                        "T		Top	切换置顶\n"
                        "Ctrl+V			粘贴\n"
                        "Esc		Escape	退出\n"
                        "Ctrl+Q		Quit	退出\n"
                        "中键点击			退出\n"
                        "右键点击			最小化\n"
                        "左键拖动			拖动图片\n"
                        "上下键/滚轮		缩放图片\n"
                        "左右键/Ctrl+滚轮		调整不透明度";
    
private:
    QLabel *lb_main = NULL; // 显示图像
    QTextEdit *txtEdit_main = NULL; // 显示文本
    QImage mainImage; // 存储图像
    QString mainTxt; // 存储文本
    
    uint8_t displayCs = DISPLAY_NONE; // 当前显示选择 0无 1图像 2文本
    
    uint8_t func = 0;
    bool ifTop = true; // 是否置顶
    bool ifTitle = true; // 是否有标题栏
    
    int imgScale = 100; // 图像缩放 默认100%
    int winOpacity = 10; // 窗口不透明度 默认10/10
    
    
    void setTop(uint8_t top); // 是否置顶
    void setTitleBarVisible(uint8_t title); // 控制标题栏显示
    uint8_t key_to_USB(int key, int Vkey); // QT键值转USB键值
    
    void clipboardPaste(); // 从剪贴板粘贴内容
    
    void imageUpdate(); // 更新图像显示
    void windowAdjust(int frame); // 自动调整窗口大小以适应图片
    
    void setImgScale(uint8_t mode, int value); // 设置图像缩放
    void setWinOpacity(uint8_t mode, int value); // 设置窗口不透明度
    
    void keyHandle(uint8_t keyValue); // 按键处理
public slots:
    void keyPressEvent(QKeyEvent *event); // 按键按下
    void keyReleaseEvent(QKeyEvent *event); // 按键抬起
    
protected:
    void mousePressEvent(QMouseEvent *event) override {
        func = 0; // 测试代码!!!
        if(event->button() == Qt::LeftButton) { // 左键
            keyHandle(kv_mouse_l); // 按键处理
            m_resizeRegion = hitTestResizeRegion(event->pos());
            m_pressPosGlobal = event->globalPos();
            m_pressGeometry = geometry();
            m_pressFrameGeometry = frameGeometry();
            // 记录指针到边缘的偏移，确保拖动时鼠标保持在边缘处
            m_offsetLeft = m_pressPosGlobal.x() - m_pressFrameGeometry.x();
            m_offsetTop = m_pressPosGlobal.y() - m_pressFrameGeometry.y();
            if(m_resizeRegion == 0){
                m_dragPos = event->globalPos() - frameGeometry().topLeft(); // 拖动窗口
                setCursor(Qt::ClosedHandCursor);
            }
            else{
                setCursor(cursorForResizeRegion(m_resizeRegion));
            }
            event->accept();
        }
        if(event->button() == Qt::MiddleButton) { // 中键
            event->accept();
        }
        if(event->button() == Qt::RightButton) { // 右键
            keyHandle(kv_mouse_r); // 按键处理
            event->accept();
        }
    }
    void mouseReleaseEvent(QMouseEvent *event) override {
        func = 0; // 测试代码!!!
        if(event->button() == Qt::LeftButton) { // 左键
            m_resizeRegion = 0;
            // 根据当前位置恢复合适的指针样式
            updateCursorForPos(mapFromGlobal(QCursor::pos()));
            event->accept();
        }
        if(event->button() == Qt::MiddleButton) { // 中键
            keyHandle(kv_mouse_m); // 按键处理
            event->accept();
        }
        if(event->button() == Qt::RightButton) { // 右键
            event->accept();
        }
    }
    void mouseMoveEvent(QMouseEvent *event) override {
        if(!(event->buttons() & Qt::LeftButton)){
            // 更新光标形状
            updateCursorForPos(event->pos());
            return;
        }
        if(m_resizeRegion != 0){
            // 调整大小
            const QPoint delta = event->globalPos() - m_pressPosGlobal;
            // 拖动中保持对应的双箭头光标
            setCursor(cursorForResizeRegion(m_resizeRegion));
            const int minW = minimumWidth() > 0 ? minimumWidth() : 50;
            const int minH = minimumHeight() > 0 ? minimumHeight() : 50;

            const bool hasH = (m_resizeRegion & (0x1 | 0x2));
            const bool hasV = (m_resizeRegion & (0x4 | 0x8));

            QRectF newFrame = QRectF(m_pressFrameGeometry);

            if(hasH && hasV){
                //沿图片真实对角线方向投影，等比缩放
                const int signX = (m_resizeRegion & 0x1) ? -1 : 1; // 左=-1 右=+1
                const int signY = (m_resizeRegion & 0x4) ? -1 : 1; // 上=-1 下=+1

                // 使用客户区作为真实对角
                const double basePicW = (double)m_pressGeometry.width();
                const double basePicH = (double)m_pressGeometry.height();
                const double dx = (double)delta.x();
                const double dy = (double)delta.y();

                // 对角方向向量 d = (±basePicW, ±basePicH)
                const double diagX = signX * basePicW;
                const double diagY = signY * basePicH;
                const double diagLenSq = diagX * diagX + diagY * diagY;

                double k = 1.0;
                if(diagLenSq > 0.0){
                    // k = 1 + (delta · d) / |d|^2
                    const double dot = dx * diagX + dy * diagY;
                    k = 1.0 + (dot / diagLenSq);
                }

                // 以 frame 的初始宽高按同一比例缩放，保持锚点
                double targetW = (double)m_pressFrameGeometry.width() * k;
                double targetH = (double)m_pressFrameGeometry.height() * k;
                // 保护避免负或过小
                targetW = MAX(minW, (int)(targetW + 0.5));
                targetH = MAX(minH, (int)(targetH + 0.5));

                if(m_resizeRegion & 0x1){ // 从左侧缩放，右边为锚点
                    qreal newLeft = m_pressFrameGeometry.right() - targetW + 1.0;
                    newFrame.setLeft(newLeft);
                    newFrame.setWidth(targetW);
                } else { // 从右侧缩放，左边为锚点
                    newFrame.setLeft(m_pressFrameGeometry.left());
                    newFrame.setWidth(targetW);
                }
                if(m_resizeRegion & 0x4){ // 从上侧缩放，底边为锚点
                    qreal newTop = m_pressFrameGeometry.bottom() - targetH + 1.0;
                    newFrame.setTop(newTop);
                    newFrame.setHeight(targetH);
                } else { // 从下侧缩放，顶边为锚点
                    newFrame.setTop(m_pressFrameGeometry.top());
                    newFrame.setHeight(targetH);
                }
            } else {
                // 单边拖动
                if(m_resizeRegion & 0x1){ // 左
                    qreal leftX = event->globalPos().x() - m_offsetLeft;
                    qreal rightX = newFrame.right();
                    qreal newW = rightX - leftX + 1.0;
                    if(newW >= minW){ newFrame.setLeft(leftX); }
                }
                if(m_resizeRegion & 0x2){ // 右
                    qreal newW = m_pressFrameGeometry.width() + delta.x();
                    if(newW >= minW) newFrame.setWidth(newW);
                }
                if(m_resizeRegion & 0x4){ // 上
                    qreal topY = event->globalPos().y() - m_offsetTop;
                    qreal bottomY = newFrame.bottom();
                    qreal newH = bottomY - topY + 1.0;
                    if(newH >= minH){ newFrame.setTop(topY); }
                }
                if(m_resizeRegion & 0x8){ // 下
                    qreal newH = m_pressFrameGeometry.height() + delta.y();
                    if(newH >= minH) newFrame.setHeight(newH);
                }
            }

            // Frame 到 客户区：对顶层窗口 setGeometry 接受屏幕坐标即可
            setGeometry(newFrame.toRect());
            if(displayCs == DISPLAY_IMG && !mainImage.isNull()){
                // 角拖动时更新图像缩放
                if(hasH && hasV){
                    const int targetW = MAX(1, newFrame.width());
                    const int targetH = MAX(1, newFrame.height());
                    const QSize imgSz = mainImage.size();
                    if(imgSz.width() > 0 && imgSz.height() > 0){
                        double rw = (double)targetW / (double)imgSz.width();
                        double rh = (double)targetH / (double)imgSz.height();
                        double r = MIN(rw, rh);
                        int newScale = (int)(r * 100.0 + 0.5);
                        newScale = LIMIT(newScale, 10, 500);
                        setImgScale(MODE_SET, newScale);
                    }
                }
            }
            event->accept();
            return;
        }
        // 拖动窗口
        move(event->globalPos() - m_dragPos);
        setCursor(Qt::ClosedHandCursor);
        event->accept();
    }
    // void mouseDoubleClickEvent(QMouseEvent *event) override {
    //     if(event->button() == Qt::LeftButton){
    //         if(isMaximized()) showNormal();
    //         else showMaximized();
    //         event->accept();
    //     }
    // }
    void wheelEvent(QWheelEvent *event) override {
        // 获取滚轮滚动方向和距离(像素或角度)
        QPoint angleDelta = event->angleDelta();  // 滚轮角度变化(一格)
        //QPoint pixelDelta = event->pixelDelta();  // 像素级滚动(高精度设备如触控板)

        if(!angleDelta.isNull()){
            if(angleDelta.y() > 0){ // 放大或上翻页
                keyHandle(kv_wheel_up); // 按键处理
            }
            else{ // 缩小或下翻页
                keyHandle(kv_wheel_down); // 按键处理
            }
        }
        event->accept();  // 标记事件已处理
    }
    void leaveEvent(QEvent *event) override {
        Q_UNUSED(event);
        unsetCursor();
    }
private:
    Ui::Widget *ui;
    QPoint m_dragPos;
    QRect m_pressFrameGeometry;
    int m_offsetLeft = 0;
    int m_offsetTop = 0;
    // 调整大小支持
    int hitTestResizeRegion(const QPoint &pos) const {
        if(!(windowFlags() & Qt::FramelessWindowHint)) return 0; // 仅无边框时启用
        const int m = 14; // 热区宽度
        const QRect r = rect();
        bool left;
        if (pos.x() <= r.left() + m) {
            left = true;
        } else {
            left = false;
        }
        bool right;
        if (pos.x() >= r.right() - m) {
            right = true;
        } else {
            right = false;
        }
        bool top;
        if (pos.y() <= r.top() + m) {
            top = true;
        } else {
            top = false;
        }
        bool bottom;
        if (pos.y() >= r.bottom() - m) {
            bottom = true;
        } else {
            bottom = false;
        }
        int region = 0;
        if(left && top) region = 0x1 | 0x4; // 左上
        else if(right && top) region = 0x2 | 0x4; // 右上
        else if(left && bottom) region = 0x1 | 0x8; // 左下
        else if(right && bottom) region = 0x2 | 0x8; // 右下
        return region;
    }
    Qt::CursorShape cursorForResizeRegion(int region) const {
        // 角落优先判断
        if( (region & 0x1) && (region & 0x4) ) return Qt::SizeFDiagCursor; // 左上
        if( (region & 0x2) && (region & 0x8) ) return Qt::SizeFDiagCursor; // 右下
        if( (region & 0x2) && (region & 0x4) ) return Qt::SizeBDiagCursor; // 右上
        if( (region & 0x1) && (region & 0x8) ) return Qt::SizeBDiagCursor; // 左下
        if( region & (0x1 | 0x2) ) return Qt::SizeHorCursor; // 左右
        if( region & (0x4 | 0x8) ) return Qt::SizeVerCursor; // 上下
        return Qt::ArrowCursor;
    }
    void updateCursorForPos(const QPoint &pos){
        int region = hitTestResizeRegion(pos);
        if(region == 0){
            setCursor(Qt::OpenHandCursor);
            return;
        }
        if((region & 0x1) && (region & 0x4)) setCursor(Qt::SizeFDiagCursor); // 左上
        else if((region & 0x2) && (region & 0x8)) setCursor(Qt::SizeFDiagCursor); // 右下
        else if((region & 0x2) && (region & 0x4)) setCursor(Qt::SizeBDiagCursor); // 右上
        else if((region & 0x1) && (region & 0x8)) setCursor(Qt::SizeBDiagCursor); // 左下
    }
    int m_resizeRegion = 0; // 0=无, 位1=左 位2=右 位4=上 位8=下
    QPoint m_pressPosGlobal;
    QRect m_pressGeometry;
};

#endif // WIDGET_H
