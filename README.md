
Gemini ile sohbet
aga githup atacam bana özet githup atacam md

GitHub depon için sunumdaki bilgilerden yola çıkarak hazırladığım Markdown (MD) formatındaki README dosyan hazır:
MD simgesi
README
 MD 
Açık

Bu taslağı doğrudan projene ekleyip repoda şık bir görünüm elde edebilirsin. Başka bir ekleme (örneğin kurulum adımları veya derleme talimatları) yapmak istersen dosyayı güncelleyebiliriz.




Gemini bir yapay zeka modeli olduğu için hata yapabilir.

# Mini Linux Kabuğu (Mini Linux Shell)

Bu proje, İşletim Sistemleri dersi kapsamında C dili ile geliştirilmiş, süreç yönetimi ve sistem çağrılarını (system calls) temel alan modüler bir mini Linux kabuğu (shell) uygulamasıdır [cite: 1]. Kullanıcı ile işletim sistemi çekirdeği (kernel) arasında köprü görevi görerek, terminal üzerinden girilen komutları ayrıştırır ve işletim sistemi üzerinde güvenli bir şekilde çalıştırır [cite: 1]. macOS (arm64) ve Linux gibi UNIX tabanlı sistemlerde derlenip çalıştırılacak şekilde tasarlanmıştır.

## 🚀 Özellikler

*   **REPL Döngüsü (Read-Parse-Execute):** Kullanıcıdan komut alır, özel karakterleri (`&`, `>`, `|`) ayrıştırır ve ilgili sistem çağrılarıyla çalıştırır [cite: 1].
*   **Süreç Yönetimi (Kutsal Üçlü):**
    *   `fork()` ile mevcut sürecin (Parent) klonu (Child) oluşturulur [cite: 1].
    *   `exec()` (örn. `execvp()`) ile Child sürecinin bellek alanına istenilen program yüklenir [cite: 1].
    *   `wait()` / `waitpid()` ile Parent süreç, Child sürecin işini bitirmesini senkronize bir şekilde bekler [cite: 1].
*   **Arka Plan İşlemleri (Background Processes - `&`):** Komut sonuna `&` eklendiğinde kabuk `wait()` çağrısını atlar ve arka planda çalışmayı sürdürürken yeni komut almaya hazır hale gelir [cite: 1].
*   **Giriş/Çıkış Yönlendirme (I/O Redirection - `>`):** `dup2()` kullanılarak dosya tanımlayıcıları (file descriptors) değiştirilir, program çıktısı ekrana değil belirtilen dosyaya (örn: `ls > a.txt`) yazdırılır [cite: 1].
*   **Borular (Pipes - `|`):** İki bağımsız program `pipe()` ve `dup2()` ile birbirine bağlanır. Birinci programın STDOUT'u, disk kullanılmadan doğrudan RAM üzerinden ikinci programın STDIN'ine aktarılır (örn: `ls | grep txt`) [cite: 1].

## 🛠 Kullanılan Temel Sistem Çağrıları

| Fonksiyon | Temel İşlevi | Dönüş Değeri |
| :--- | :--- | :--- |
| `fork()` | Yeni bir süreç (process) yaratır. [cite: 1] | Parent'a Child PID, Child'a 0, hatada -1 [cite: 1] |
| `execvp()` | Programı mevcut sürecin belleğine yükler. [cite: 1] | Başarılıysa dönmez. Hatada -1 [cite: 1] |
| `waitpid()` | Belirtilen sürecin bitmesini bekler. [cite: 1] | Biten sürecin PID'si veya hatada -1 [cite: 1] |
| `pipe()` | Tek yönlü IPC veri kanalı açar. [cite: 1] | Başarılıysa 0, hatada -1 [cite: 1] |

## 🧠 Tasarım Felsefesi
*   **Güvenlik ve İzolasyon:** Kabuk kendi kod alanında çalışır; kullanıcı programlarının hataları ana kabuğu çökertmez [cite: 1].
*   **Senkronizasyon:** Çıktıların ekranda karışmaması için süreçlerin doğru zamanlamayla (wait) yönetilmesi sağlanmıştır [cite: 1].

---
**Geliştirici:** Mustafa Can Avcı [cite: 1]
README.md
README.md görüntüleniyor.
