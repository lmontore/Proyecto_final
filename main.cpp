#include <QApplication>
#include <QGraphicsView>
#include "gui/EscenaNivel1.h"
#include "gui/EscenaNivel2.h"
#include "gui/GestorSonido.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QGraphicsView vista;
    vista.setWindowTitle("Ferrocarril de Antioquia 2.5D - Nivel 1: La Quiebra");
    vista.setFixedSize(1026, 602);
    vista.setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    vista.setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    auto* gestorSonido = new GestorSonido(&vista);
    gestorSonido->reproducirMusica("qrc:/assets/sonidos/musica_nivel1.ogg");

    auto* escena1 = new EscenaNivel1(&vista);
    escena1->setGestorSonido(gestorSonido);
    vista.setScene(escena1);

    QObject::connect(escena1, &EscenaNivel1::nivel1Completado, [&]() {
        vista.setWindowTitle("Ferrocarril de Antioquia 2.5D - Nivel 2: Sobre la Caldera del Convoy No. 19");
        gestorSonido->reproducirMusica("qrc:/assets/sonidos/musica_nivel2.ogg");
        gestorSonido->reproducirTren();

        auto* escena2 = new EscenaNivel2(&vista);
        escena2->setGestorSonido(gestorSonido);
        vista.setScene(escena2);
        escena2->setFocus();
        escena1->deleteLater();
    });

    vista.show();
    return app.exec();
}