#include <iostream>
#include <QApplication>
#include <QLabel>
#include <QImage>
#include <QPainter>
#include <QRandomGenerator>

using namespace std;

const int N = 10000;

const int W = 800, H = 800;
const float xmin = 0.0f, xmax = 1.0f;
const float ymin = 0.0f, ymax = 1.0f;
const float cx = 0.5f, cy = 0.5f, r = 0.5f;

static inline float mapX(float x){ return (x - xmin) * (W / (xmax - xmin)); }
static inline float mapY(float y){ return H - (y - ymin) * (H / (ymax - ymin)); }

int main(int argc, char *argv[]){
    QApplication app(argc, argv);
    auto generator = QRandomGenerator::global();

    QImage img(W, H, QImage::Format_ARGB32);
    img.fill(Qt::white);
    QPainter p(&img);

    const int M = 720;
    float theta0 = 0.0f;
    float x0 = cx + r * cos(theta0);
    float y0 = cy + r * sin(theta0);
    float sx0 = mapX(x0), sy0 = mapY(y0);
    for(int i = 1; i <= M; ++i){
        float t = float(i) / float(M);
        float th = t * 2.0f * 3.1415926535f;
        float x = cx + r * cos(th);
        float y = cy + r * sin(th);
        float sx = mapX(x), sy = mapY(y);
        p.drawLine(QPointF(sx0, sy0), QPointF(sx, sy));
        sx0 = sx; sy0 = sy;
    }

    QLabel view;
    view.setPixmap(QPixmap::fromImage(img));
    view.resize(W, H);
    view.show();

    // Monte Carlo
    int inside = 0;

    for(int i = 0; i < N; ++i){
        float x = float(generator->generateDouble());
        float y = float(generator->generateDouble());

        float dx = x - cx;
        float dy = y - cy;
        bool in = (dx*dx + dy*dy) <= r*r;
        if (in) inside++;

        int px = int(mapX(x));
        int py = int(mapY(y));
        p.fillRect(px - 1, py - 1, 3, 3, in ? Qt::green : Qt::red);

        view.setPixmap(QPixmap::fromImage(img));
        QApplication::processEvents();
    }

    float pi_est = 4.000000f * (float(inside) / float(N));
    std::cout << "inside=" << inside << "/" << N << "  pi≈" << pi_est << std::endl;

    return app.exec();
}