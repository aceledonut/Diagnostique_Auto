#ifndef MUX_H
#define MUX_H
class MainWindow;

class MUX
{
public:

    // Pointeur vers MainWindow
    MainWindow *mainWindow;

    void rechercherCartes();
    void ouvrirComCarte();
    void fermerComCarte();
};

#endif // MUX_H
