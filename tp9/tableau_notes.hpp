#pragma once
#include <cstddef>
#include <algorithm>
#include <utility>
#include <type_traits>

class TableauNotes {
private:
    double* data_ = nullptr;
    std::size_t taille_ = 0;
    std::size_t capacite_ = 0;

public:
    // Constructeur par defaut
    TableauNotes() = default;

    // Constructeur avec taille
    explicit TableauNotes(std::size_t n, double valeur = 0.0)
        : data_(n ? new double[n] : nullptr), taille_(n), capacite_(n) {
        std::fill(data_, data_ + n, valeur);
    }

    // Destructeur
    ~TableauNotes() { delete[] data_; }

    // Constructeur de copie - copie profonde
    TableauNotes(const TableauNotes& autre)
        : data_(autre.capacite_ ? new double[autre.capacite_] : nullptr),
          taille_(autre.taille_), capacite_(autre.capacite_) {
        std::copy(autre.data_, autre.data_ + autre.taille_, data_);
    }

    // Constructeur de deplacement - noexcept OBLIGATOIRE
    TableauNotes(TableauNotes&& autre) noexcept
        : data_(autre.data_), taille_(autre.taille_), capacite_(autre.capacite_) {
        autre.data_ = nullptr;
        autre.taille_ = 0;
        autre.capacite_ = 0;
    }

    // === PARTIE B : Copie-et-echange ===
    friend void swap(TableauNotes& a, TableauNotes& b) noexcept {
        using std::swap;
        swap(a.data_, b.data_);
        swap(a.taille_, b.taille_);
        swap(a.capacite_, b.capacite_);
    }

    // UN SEUL operateur d'affectation par valeur
    TableauNotes& operator=(TableauNotes autre) noexcept {
        swap(*this, autre);
        return *this;
    }

    // Utilitaires
    std::size_t taille() const { return taille_; }
    double& operator[](std::size_t i) { return data_[i]; }
    const double& operator[](std::size_t i) const { return data_[i]; }

    void ajouter(double v) {
        if (taille_ == capacite_) {
            std::size_t nouvelle = capacite_ == 0 ? 1 : capacite_ * 2;
            double* nouveau = new double[nouvelle];
            std::copy(data_, data_ + taille_, nouveau);
            delete[] data_;
            data_ = nouveau;
            capacite_ = nouvelle;
        }
        data_[taille_++] = v;
    }
};

// === PARTIE A.4 ===
static_assert(std::is_copy_constructible_v<TableauNotes>);
static_assert(std::is_nothrow_move_constructible_v<TableauNotes>);
static_assert(std::is_nothrow_move_assignable_v<TableauNotes>);
