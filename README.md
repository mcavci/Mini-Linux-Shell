
# 🐧 Mini Linux Shell

İşletim Sistemleri dersi kapsamında C dili ile geliştirilmiş, süreç yönetimi ve sistem çağrılarını (system calls) temel alan modüler bir mini Linux kabuğu (shell) uygulamasıdır. Kullanıcı ile işletim sistemi çekirdeği (kernel) arasındaki köprü görevini üstlenerek, terminal üzerinden girilen komutları güvenli bir şekilde ayrıştırır ve çalıştırır.

## 🚀 Özellikler

* **REPL Döngüsü (Read-Parse-Execute):** Kullanıcı girdilerini okur, boşluklara ve özel karakterlere (`&`, `>`, `|`) göre ayrıştırır ve işletir.
* **Süreç Yönetimi (Kutsal Üçlü):**
  * `fork()` ile mevcut sürecin (Parent) klonu (Child) oluşturulur, böylece kabuk kendi kendini yok etmeden yeni programlar çalıştırabilir.
  * `exec()` ile Child sürecinin bellek alanı temizlenip istenilen program yüklenir.
  * `wait()` ile Parent süreç, Child sürecin işini bitirmesini senkronize bir şekilde bekler.
* **Arka Plan İşlemleri (Background Processes):** Komut sonuna `&` eklendiğinde (örn: `sleep 10 &`), ana kabuk `wait()` çağrısını atlar ve arka planda çalışmayı sürdürürken anında yeni komut almaya hazır hale gelir.
* **G/Ç Yönlendirme (I/O Redirection):** `dup2()` kullanılarak dosya tanımlayıcıları (File Descriptors) değiştirilir. Çıktılar ekrana (STDOUT) basılmak yerine dosyalara yazılır (örn: `ls > a.txt`).
* **Borular (Pipes):** `pipe()` ve `dup2()` fonksiyonları ile süreçler arası iletişim (IPC) kurularak, bir komutun çıktısı disk kullanılmadan doğrudan RAM üzerinden diğerinin girdisi olarak aktarılır (örn: `ls | grep txt`).

## 🛠 Kullanılan Sistem Çağrıları (System Calls)

| Fonksiyon | Temel İşlevi | Dönüş Değeri (Return) |
| :--- | :--- | :--- |
| `fork()` | Yeni bir süreç (process) yaratır. | Parent'a Child PID, Child'a 0, hatada -1 |
| `execvp()` | Programı mevcut sürecin belleğine yükler. | Başarılıysa dönmez. Hatada -1 |
| `waitpid()` | Belirtilen sürecin bitmesini bekler. | Biten sürecin PID'si veya hatada -1 |
| `pipe()` | Tek yönlü IPC veri kanalı açar. | Başarılıysa 0, hatada -1 |

## 🧠 Tasarım Felsefesi

* **Güvenlik ve İzolasyon:** Kabuk kendi kod alanında çalışır. Çalıştırılan kullanıcı programlarındaki olası hatalar ana kabuğun çökmesine neden olmaz.
* **Senkronizasyon:** İşlemlerin ekranda birbirine karışmaması için Parent ve Child süreçler doğru şekilde senkronize edilir.

## 💻 Derleme ve Çalıştırma

Proje UNIX tabanlı sistemler ve macOS (arm64 mimarisi) ortamlarında derlenip çalıştırılmak üzere tasarlanmıştır.

```bash
# Projeyi derlemek için
gcc -o minishell main.c

# veya Makefile mevcutsa
make

# Kabuğu başlatmak için
./minishell
```

## 👨‍💻 Geliştirici
**Mustafa Can Avcı**
