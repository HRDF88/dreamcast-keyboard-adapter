#pragma once

#include "DreamcastKeyboardReport.h"

/**
 * Source d'entrée capable de fournir l'état d'un clavier Dreamcast.
 *
 * L'implémentation peut être :
 * - un bouton de test ;
 * - un vrai clavier connecté au bus Maple.
 */
class DreamcastKeyboardInput {
public:
    virtual ~DreamcastKeyboardInput() = default;

    virtual void begin() = 0;

    /**
     * Lit l'état actuel du clavier.
     *
     * @return true si un rapport valide a été obtenu.
     */
    virtual bool read(DreamcastKeyboardReport& report) = 0;
};