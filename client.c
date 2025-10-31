#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h> 

#define PORT 5550       
#define SERVER_IP "10.142.1.191" 
#define HELLO_MSG "merhaba\n"
#define BUFFER_SIZE 1024

int main() {
    int client_fd; 
    struct sockaddr_in server_addr; 
    char buffer[BUFFER_SIZE] = {0};
    int valread;
    int exit_flag = 0; 
    
    // ... (Soket Oluşturma ve Bağlantı Kurma kodları aynı) ...
    if ((client_fd = socket(2, 1, 0)) < 0) { 
        perror("Soket oluşturma hatası"); return 1;
    }
    memset(&server_addr, '0', sizeof(server_addr)); 
    server_addr.sin_family = 2; 
    server_addr.sin_port = htons(PORT); 
    if (inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr) <= 0) {
        perror("Geçersiz IP adresi"); close(client_fd); return 1;
    }
    if (connect(client_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bağlantı hatası"); close(client_fd); return 1;
    }
    printf("Sunucuya başarıyla bağlandı.\n");

    // 3. İlk Mesajı Gönderme
    if (send(client_fd, HELLO_MSG, strlen(HELLO_MSG), 0) < 0) {
        perror("İlk mesaj gönderme hatası"); close(client_fd); return 1;
    }
    printf("İstemci: %s", HELLO_MSG);

    // 4. Merhaba Döngüsü (Doğal Akış)
    while (1) {
        valread = recv(client_fd, buffer, BUFFER_SIZE - 1, 0); 
        if (valread <= 0) {
            printf("Bağlantı kesildi.\n"); break;
        }
        buffer[valread] = '\0'; 
        printf("Sunucudan gelen: %s", buffer);
        
        if (strstr(buffer, "merhaba") != NULL && strstr(buffer, "Derdin ne senin?") == NULL) {
            send(client_fd, HELLO_MSG, strlen(HELLO_MSG), 0);
            printf("İstemci yanıtı: %s", HELLO_MSG);
        } 
        else if (strstr(buffer, "Derdin ne senin?") != NULL) {
            printf("Sunucu pes etti. Öğrenci numarası gönderme sırası bizde.\n");
            fflush(stdout);
            exit_flag = 2; 
            break;
        }
        
        memset(buffer, 0, sizeof(buffer)); 
    } 
    
    // 5. VE 6. ADIM: KAYIT ONAYINI ALMA MANTIĞI
    if (exit_flag == 2) { 

        // Öğrenci Numarasını Gönderme
        char student_id[20];
        printf("Lütfen öğrenci numaranızı girin: ");
        fflush(stdout); 

        if (fgets(student_id, sizeof(student_id), stdin) != NULL) {
            send(client_fd, student_id, strlen(student_id), 0); 
            printf("Öğrenci numarası gönderildi: %s", student_id);
        }
        
        // KAYIT ONAYINI ALMA (Bağlantı Kapanana Kadar Oku)
        printf("--- Sunucu Son Yanıtları ---\n");
        memset(buffer, 0, sizeof(buffer));
        
        while ((valread = recv(client_fd, buffer, BUFFER_SIZE - 1, 0)) > 0) {
            buffer[valread] = '\0';
            printf("%s", buffer);
            memset(buffer, 0, sizeof(buffer));
        }

        printf("\n--- Yanıt Sonu ---\n");
    }

    // 6. Bağlantıyı kapat
    close(client_fd);
    printf("Bağlantı kapatıldı. Program sonlandı.\n");

    return 0;
}
