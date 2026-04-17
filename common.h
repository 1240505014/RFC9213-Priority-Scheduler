#ifndef COMMON_H
#define COMMON_H

// Her bir isteği temsil eden yapı
typedef struct {
    int id;               // İstek numarası
    int priority;         // RFC 9213'ten gelecek öncelik (0-7 arası)
    char description[128]; // İstek içeriği
} Request;

#endif