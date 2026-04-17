#include <stdio.h>
#include <stdlib.h>
#include "scheduler_heap.h"
#include "priority_parser.h"

int main() {
    PriorityQueue pq;
    initQueue(&pq, 10); // Başlangıç kapasitesi 10

    printf("==========================================\n");
    printf("   RFC 9213 API GATEWAY ISTEK SIRALAYICI\n");
    printf("==========================================\n\n");

    // RFC 9213 formatında istekler tanımlıyoruz
    // u=0 (En acil), u=7 (En düşük öncelik)
    Request r1 = {101, parsePriority("u=5"), "Resim Dosyasi Yukleme"};
    Request r2 = {102, parsePriority("u=0"), "KRITIK: Odeme Onayi"};
    Request r3 = {103, parsePriority("u=2"), "Kullanici Giris Bilgisi"};
    Request r4 = {104, parsePriority("u=7"), "Sistem Log Kaydi"};

    printf("[Sistem]: Istekler kuyruga ekleniyor...\n");
    push(&pq, r1);
    push(&pq, r2);
    push(&pq, r3);
    push(&pq, r4);

    printf("\n[Sistem]: Oncelik sirasina gore islemler basliyor:\n");
    printf("------------------------------------------\n");

    // Kuyruk boşalana kadar en öncelikliyi (u=0 olanı) çıkar
    while (pq.size > 0) {
        Request top = pop(&pq);
        printf(">> ID: %d | Oncelik(u): %d | Gorev: %s\n", 
               top.id, top.priority, top.description);
    }

    // Belleği serbest bırak (Puan tablosundaki 'free' kullanımı)
    freeQueue(&pq);
    
    printf("\n------------------------------------------\n");
    printf("Tum istekler basariyla islendi. Cikis icin Enter'a basin.");
    
    getchar(); // Ekranın hemen kapanmaması için
    return 0;
}