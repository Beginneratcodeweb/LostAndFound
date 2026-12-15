#define _WIN32_WINNT 0x0A00
#include "httplib.h"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Akun {
    std::string username;
    std::string password;
};

struct Barang {
    int id;
    std::string nama;
    std::string deskripsi;
    std::string lokasi;
    std::string waktu;
    std::string noWA;
};

// Penyimpanan sementara pengganti database
std::vector<Akun> daftarAkun = {{"admin", "123"}};
std::vector<Barang> daftarBarang = {
    {1, "Dompet Kulit", "Dompet hitam ada stiker kucing", "Kantin", "10:30", "6281234567890"}
};

std::string keHurufKecil(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return s;
}

// Bagian Gilang: Hitung skor Auto Match
int hitungSkor(const Barang& b, const std::string& cariLokasi, const std::string& kataKunci) {
    int skor = 0;
    if (!cariLokasi.empty() && keHurufKecil(b.lokasi).find(keHurufKecil(cariLokasi)) != std::string::npos) {
        skor += 40;
    }
    std::istringstream iss(keHurufKecil(kataKunci));
    std::string kata;
    std::string teks = keHurufKecil(b.nama + " " + b.deskripsi);
    while (iss >> kata) {
        if (teks.find(kata) != std::string::npos) skor += 15;
    }
    return skor;
}

// Ilustrasi SVG kardus + kaca pembesar di kanan atas
std::string svgHero() {
    return "<svg width='120' height='92' viewBox='0 0 120 92' fill='none' xmlns='http://www.w3.org/2000/svg'>"
           "<ellipse cx='60' cy='82' rx='46' ry='7' fill='#dbeafe'/>"
           "<path d='M28 30L56 18L84 30V64L56 76L28 64V30Z' fill='#f6ad7b'/>"
           "<path d='M56 18L84 30V64L56 76V42L28 30L56 18Z' fill='#e68a4d'/>"
           "<path d='M28 30L56 42L84 30L56 18L28 30Z' fill='#fbd3b6'/>"
           "<circle cx='82' cy='54' r='18' fill='#eff6ff' stroke='#2563eb' stroke-width='5'/>"
           "<line x1='95' y1='67' x2='109' y2='81' stroke='#1e40af' stroke-width='6' stroke-linecap='round'/>"
           "</svg>";
}

// Ilustrasi SVG papan klip di panel kiri kartu
std::string svgPanel(const std::string& judulPanel, const std::string& subPanel) {
    return "<div class='left-panel'>"
           "<svg width='92' height='92' viewBox='0 0 96 96' fill='none' xmlns='http://www.w3.org/2000/svg'>"
           "<rect x='18' y='16' width='50' height='64' rx='10' fill='#ffffff' stroke='#3b82f6' stroke-width='3'/>"
           "<rect x='33' y='10' width='20' height='10' rx='4' fill='#2563eb'/>"
           "<rect x='28' y='32' width='28' height='5' rx='2.5' fill='#93c5fd'/>"
           "<rect x='28' y='44' width='22' height='5' rx='2.5' fill='#bfdbfe'/>"
           "<rect x='28' y='56' width='26' height='5' rx='2.5' fill='#bfdbfe'/>"
           "<circle cx='66' cy='62' r='13' fill='#eff6ff' stroke='#2563eb' stroke-width='4'/>"
           "<line x1='76' y1='72' x2='86' y2='82' stroke='#1d4ed8' stroke-width='5' stroke-linecap='round'/>"
           "</svg>"
           "<h4>" + judulPanel + "</h4>"
           "<p>" + subPanel + "</p>"
           "<div class='accent-bar'></div>"
           "</div>";
}

// Kerangka Layout Sidebar + Kartu Utama (100% C++)
std::string bungkusHalaman(const std::string& judul, const std::string& sideAktif,
                           const std::string& tabAktif, const std::string& isiKartu) {
    auto sCls = [&](const std::string& s) { return s == sideAktif ? "s-link active" : "s-link"; };
    auto tCls = [&](const std::string& t) { return t == tabAktif ? "tab active" : "tab"; };

    return "<!DOCTYPE html><html lang='id'><head><meta charset='UTF-8'>"
           "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
           "<title>" + judul + "</title>"
           "<style>"
           "*{box-sizing:border-box;margin:0;padding:0;}"
           "body{font-family:'Segoe UI',system-ui,-apple-system,sans-serif;background:#eef4ff;color:#0f172a;display:flex;min-height:100vh;}"
           ".sidebar{width:215px;background:linear-gradient(180deg,#1d4ed8 0%,#1e3a8a 100%);color:#fff;padding:24px 16px;display:flex;flex-direction:column;justify-content:space-between;flex-shrink:0;}"
           ".logo{text-align:center;margin-bottom:28px;}"
           ".logo h1{font-size:20px;line-height:1.2;margin-top:8px;}"
           ".s-link{display:flex;align-items:center;gap:10px;color:#dbeafe;text-decoration:none;padding:11px 14px;border-radius:10px;font-size:14px;font-weight:600;margin-bottom:6px;transition:0.2s;}"
           ".s-link:hover,.s-link.active{background:rgba(255,255,255,0.2);color:#fff;}"
           ".tagline{font-size:13px;font-style:italic;color:#fde68a;text-align:center;line-height:1.4;padding-top:16px;}"
           ".main{flex:1;padding:24px 32px;background:radial-gradient(circle at top right,#e0e7ff,#f8fafc 60%);}"
           ".topbar{display:flex;justify-content:flex-end;gap:12px;margin-bottom:8px;}"
           ".icon-btn{width:36px;height:36px;border-radius:50%;background:#fff;display:flex;align-items:center;justify-content:center;box-shadow:0 2px 8px rgba(0,0,0,0.06);font-size:16px;position:relative;}"
           ".dot{width:8px;height:8px;background:#ef4444;border-radius:50%;position:absolute;top:6px;right:7px;}"
           ".hero{display:flex;align-items:center;justify-content:space-between;max-width:860px;margin:0 auto 18px;}"
           ".hero h2{font-size:32px;color:#0f172a;margin-bottom:4px;}"
           ".hero p{color:#475569;font-size:15px;}"
           ".card-wrap{max-width:860px;margin:0 auto;background:#fff;border-radius:20px;padding:22px 26px;box-shadow:0 14px 34px rgba(30,58,138,0.08);border:1px solid #e2e8f0;}"
           ".tabs{display:grid;grid-template-columns:repeat(3,1fr);gap:12px;margin-bottom:22px;}"
           ".tab{text-align:center;text-decoration:none;padding:12px;border-radius:12px;background:#f1f5f9;color:#475569;font-weight:600;font-size:14px;transition:0.2s;}"
           ".tab:hover{background:#e2e8f0;}"
           ".tab.active{background:linear-gradient(90deg,#2563eb,#1d4ed8);color:#fff;box-shadow:0 6px 14px rgba(37,99,235,0.28);}"
           ".grid-body{display:grid;grid-template-columns:240px 1fr;gap:24px;align-items:stretch;}"
           ".left-panel{background:linear-gradient(180deg,#f1f5ff 0%,#e8f0fe 100%);border-radius:16px;padding:24px 18px;display:flex;flex-direction:column;align-items:center;justify-content:center;text-align:center;}"
           ".left-panel h4{margin:14px 0 8px;font-size:17px;color:#0f172a;}"
           ".left-panel p{font-size:13px;color:#475569;line-height:1.5;}"
           ".accent-bar{width:46px;height:4px;background:#3b82f6;border-radius:999px;margin-top:14px;}"
           ".form-area{display:flex;flex-direction:column;justify-content:center;}"
           ".row2{display:grid;grid-template-columns:1fr 1fr;gap:12px;}"
           "label{display:block;font-size:13px;font-weight:700;color:#1e293b;margin-bottom:6px;}"
           "input{width:100%;padding:11px 13px;margin-bottom:14px;border:1px solid #cbd5e1;border-radius:10px;font-size:14px;background:#f8fafc;}"
           "input:focus{outline:none;border-color:#2563eb;background:#fff;box-shadow:0 0 0 3px rgba(37,99,235,0.14);}"
           "button,.btn{width:100%;padding:13px;border:none;border-radius:10px;background:linear-gradient(90deg,#2563eb,#1d4ed8);color:#fff;font-size:14px;font-weight:700;cursor:pointer;text-decoration:none;display:inline-block;text-align:center;}"
           ".wa{background:#16a34a;margin-top:10px;}"
           ".item-card{border:1px solid #e2e8f0;background:#f8fafc;padding:14px;border-radius:12px;margin-top:12px;}"
           ".item-top{display:flex;justify-content:space-between;align-items:center;margin-bottom:6px;}"
           ".badge{background:#dbeafe;color:#1d4ed8;font-size:12px;font-weight:700;padding:4px 10px;border-radius:999px;}"
           ".alert-ok{background:#dcfce7;color:#166534;padding:12px;border-radius:10px;margin-bottom:12px;font-size:14px;}"
           ".alert-err{background:#fee2e2;color:#991b1b;padding:12px;border-radius:10px;margin-bottom:12px;font-size:14px;}"
           "@media(max-width:768px){body{flex-direction:column;}.sidebar{width:100%;flex-direction:row;align-items:center;}.tagline{display:none;}.grid-body,.row2{grid-template-columns:1fr;}}"
           "</style></head><body>"
           "<aside class='sidebar'>"
           "<div><div class='logo'>"
           "<svg width='40' height='40' viewBox='0 0 48 48' fill='none'><rect x='8' y='14' width='24' height='22' rx='4' fill='#fff'/><circle cx='32' cy='30' r='8' fill='#bfdbfe' stroke='#1e3a8a' stroke-width='3'/></svg>"
           "<h1>Lost &amp;<br>Found</h1></div>"
           "<a class='" + sCls("beranda") + "' href='/lapor'>Beranda</a>"
           "<a class='" + sCls("tentang") + "' href='/tentang'>Tentang</a>"
           "<a class='" + sCls("bantuan") + "' href='/bantuan'>Bantuan</a>"
           "</div>"
           "<div class='tagline'>Temukan atau Kembalikan,<br>Bersama Kita!</div>"
           "</aside>"
           "<main class='main'>"
           "<div class='topbar'><div class='icon-btn'>&#128276;<span class='dot'></span></div><div class='icon-btn'>&#128100;</div></div>"
           "<div class='hero'><div><h2>Lost &amp; Found</h2><p>Laporkan barang yang ditemukan atau dicari dengan mudah.</p></div>" + svgHero() + "</div>"
           "<div class='card-wrap'>"
           "<div class='tabs'>"
           "<a class='" + tCls("login") + "' href='/'>Login</a>"
           "<a class='" + tCls("lapor") + "' href='/lapor'>Lapor Temuan</a>"
           "<a class='" + tCls("cari") + "' href='/cari'>Cari Barang</a>"
           "</div>" + isiKartu + "</div></main></body></html>";
}

int main() {
    httplib::Server svr;

    // 1. HALAMAN LOGIN (Hizran - Akun)
    svr.Get("/", [](const httplib::Request&, httplib::Response& res) {
        std::string isi = "<div class='grid-body'>" +
            svgPanel("Masuk Akun", "Login untuk melapor atau mencari barang yang hilang.") +
            "<div class='form-area'><form method='POST' action='/login'>"
            "<label>Username</label><input name='username' placeholder='Contoh: admin' required>"
            "<label>Password</label><input type='password' name='password' placeholder='Contoh: 123' required>"
            "<button type='submit'>Masuk Sekarang &rsaquo;</button></form></div></div>";
        res.set_content(bungkusHalaman("Login - Lost & Found", "beranda", "login", isi), "text/html");
    });

    svr.Post("/login", [](const httplib::Request& req, httplib::Response& res) {
        std::string u = req.get_param_value("username");
        std::string p = req.get_param_value("password");
        for (const auto& a : daftarAkun) {
            if (a.username == u && a.password == p) {
                res.set_redirect("/lapor");
                return;
            }
        }
        std::string isi = "<div class='alert-err'>Username atau password salah!</div><a class='btn' href='/'>Coba Lagi</a>";
        res.set_content(bungkusHalaman("Login Gagal", "beranda", "login", isi), "text/html");
    });

    // 2. HALAMAN LAPOR TEMUAN (Nayarra - Laporan Barang)
    svr.Get("/lapor", [](const httplib::Request&, httplib::Response& res) {
        std::string isi = "<div class='grid-body'>" +
            svgPanel("Lapor Barang Ditemukan", "Bantu pemilik barang untuk menemukannya kembali.") +
            "<div class='form-area'><form method='POST' action='/lapor'>"
            "<label>Nama Barang</label><input name='nama' placeholder='Misal: Kunci Motor Honda' required>"
            "<label>Deskripsi &amp; Kata Kunci</label><input name='deskripsi' placeholder='Ciri khusus, warna, stiker, dll' required>"
            "<div class='row2'>"
            "<div><label>Lokasi Ditemukan</label><input name='lokasi' placeholder='Misal: Kantin' required></div>"
            "<div><label>Waktu Ditemukan</label><input name='waktu' placeholder='Misal: 10:30' required></div>"
            "</div>"
            "<label>Nomor WhatsApp Penemu</label><input name='nowa' placeholder='Gunakan awalan 62 (contoh: 6281234567890)' required>"
            "<button type='submit'>Simpan Laporan &rsaquo;</button></form></div></div>";
        res.set_content(bungkusHalaman("Lapor Temuan - Lost & Found", "beranda", "lapor", isi), "text/html");
    });

    svr.Post("/lapor", [](const httplib::Request& req, httplib::Response& res) {
        int idBaru = (int)daftarBarang.size() + 1;
        daftarBarang.push_back({
            idBaru, req.get_param_value("nama"), req.get_param_value("deskripsi"),
            req.get_param_value("lokasi"), req.get_param_value("waktu"), req.get_param_value("nowa")
        });
        std::string isi = "<div class='alert-ok'>Laporan barang berhasil disimpan!</div><a class='btn' href='/cari'>Cari Barang Sekarang</a>";
        res.set_content(bungkusHalaman("Tersimpan", "beranda", "lapor", isi), "text/html");
    });

    // 3. HALAMAN CARI & AUTO MATCH (Gilang - Auto Match)
    svr.Get("/cari", [](const httplib::Request& req, httplib::Response& res) {
        std::string lok = req.get_param_value("lokasi");
        std::string kata = req.get_param_value("kata");

        std::string hasilHtml;
        if (!lok.empty() || !kata.empty()) {
            std::vector<std::pair<int, int>> hasil;
            for (int i = 0; i < (int)daftarBarang.size(); ++i) {
                int s = hitungSkor(daftarBarang[i], lok, kata);
                if (s > 0) hasil.push_back({s, i});
            }
            std::sort(hasil.rbegin(), hasil.rend());
            if (hasil.empty()) {
                hasilHtml = "<div class='alert-err' style='margin-top:14px;'>Belum ada barang yang cocok.</div>";
            } else {
                for (auto& [skor, idx] : hasil) {
                    const auto& b = daftarBarang[idx];
                    hasilHtml += "<div class='item-card'><div class='item-top'><b>" + b.nama + "</b>"
                                 "<span class='badge'>Skor: " + std::to_string(skor) + "</span></div>"
                                 "<p style='font-size:13px;color:#475569;margin-bottom:10px;'>" + b.deskripsi + "</p>"
                                 "<a class='btn' href='/verifikasi?id=" + std::to_string(b.id) + "'>Ini Barang Saya (Verifikasi)</a></div>";
                }
            }
        }

        std::string isi = "<div class='grid-body'>" +
            svgPanel("Cari Barang Hilang", "Sistem Auto Match akan mengurutkan barang dengan skor kemiripan tertinggi.") +
            "<div class='form-area'><form method='GET' action='/cari'>"
            "<label>Perkiraan Lokasi Hilang</label><input name='lokasi' placeholder='Misal: Kantin' value='" + lok + "'>"
            "<label>Kata Kunci / Deskripsi</label><input name='kata' placeholder='Misal: dompet hitam' value='" + kata + "'>"
            "<button type='submit'>Cari Rekomendasi &rsaquo;</button></form>" + hasilHtml + "</div></div>";
        res.set_content(bungkusHalaman("Cari Barang - Lost & Found", "beranda", "cari", isi), "text/html");
    });

    // 4. HALAMAN VERIFIKASI & WA (Farel - Sistem Verifikasi)
    svr.Get("/verifikasi", [](const httplib::Request& req, httplib::Response& res) {
        std::string id = req.get_param_value("id");
        std::string isi = "<div class='grid-body'>" +
            svgPanel("Verifikasi Kepemilikan", "Isi lokasi atau waktu kehilangan untuk membuka kontak WhatsApp penemu.") +
            "<div class='form-area'><form method='POST' action='/verifikasi'>"
            "<input type='hidden' name='id' value='" + id + "'>"
            "<label>Lokasi Barang Hilang</label><input name='tebak_lokasi' placeholder='Misal: Kantin'>"
            "<label>Waktu Perkiraan</label><input name='tebak_waktu' placeholder='Misal: 10:30'>"
            "<button type='submit'>Cek Verifikasi &rsaquo;</button></form></div></div>";
        res.set_content(bungkusHalaman("Verifikasi", "beranda", "cari", isi), "text/html");
    });

    svr.Post("/verifikasi", [](const httplib::Request& req, httplib::Response& res) {
        int id = 0;
        try { id = std::stoi(req.get_param_value("id")); } catch (...) {}
        std::string tLok = req.get_param_value("tebak_lokasi");
        std::string tWkt = req.get_param_value("tebak_waktu");

        for (const auto& b : daftarBarang) {
            if (b.id == id) {
                bool cocokLok = !tLok.empty() && keHurufKecil(b.lokasi) == keHurufKecil(tLok);
                bool cocokWkt = !tWkt.empty() && keHurufKecil(b.waktu) == keHurufKecil(tWkt);
                if (cocokLok || cocokWkt) {
                    std::string urlWA = "https://wa.me/" + b.noWA + "?text=Halo,%20saya%20pemilik%20barang%20yang%20kamu%20temukan";
                    std::string isi = "<div class='alert-ok'>Verifikasi berhasil! Silakan hubungi penemu lewat WhatsApp:</div>"
                                      "<a class='btn wa' target='_blank' href='" + urlWA + "'>Chat Penemu via WhatsApp</a>";
                    res.set_content(bungkusHalaman("Berhasil", "beranda", "cari", isi), "text/html");
                    return;
                }
            }
        }
        std::string isi = "<div class='alert-err'>Lokasi atau waktu belum cocok. Silakan coba lagi.</div><a class='btn' href='/cari'>Kembali</a>";
        res.set_content(bungkusHalaman("Gagal", "beranda", "cari", isi), "text/html");
    });

    // HALAMAN TENTANG & BANTUAN (Menu Sidebar)
    svr.Get("/tentang", [](const httplib::Request&, httplib::Response& res) {
        std::string isi = "<h3 style='margin-bottom:8px;'>Tentang Aplikasi</h3>"
                          "<p style='color:#475569;line-height:1.6;'>Aplikasi web Lost &amp; Found ini dibuat dengan C++ murni tanpa database, "
                          "dilengkapi fitur Auto Match berbasis skor dan verifikasi kepemilikan menuju WhatsApp penemu.</p>";
        res.set_content(bungkusHalaman("Tentang", "tentang", "", isi), "text/html");
    });

    svr.Get("/bantuan", [](const httplib::Request&, httplib::Response& res) {
        std::string isi = "<h3 style='margin-bottom:8px;'>Panduan Penggunaan</h3>"
                          "<p style='color:#475569;line-height:1.6;'>1. Masuk melalui menu Login.<br>"
                          "2. Gunakan tab <b>Lapor Temuan</b> untuk mencatat barang ditemukan.<br>"
                          "3. Gunakan tab <b>Cari Barang</b> untuk mencari lewat Auto Match dan verifikasi WhatsApp.</p>";
        res.set_content(bungkusHalaman("Bantuan", "bantuan", "", isi), "text/html");
    });

    std::cout << "Lost & Found jalan di http://localhost:8080\n";
    svr.listen("0.0.0.0", 8080);
    return 0;
}