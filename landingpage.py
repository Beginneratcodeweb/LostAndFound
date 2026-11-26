
import streamlit as st

st.set_page_config(
    page_title="Lost and Found",
    page_icon="🔎",
    layout="wide"
)

st.title("Lost and Found")
st.write("Sistem Informasi Barang Hilang dan Ditemukan")

st.divider()

st.subheader("Selamat Datang!")

st.write(
    "Platform untuk membantu mahasiswa "
    "melaporkan dan menemukan barang yang hilang "
    "di lingkungan kampus."
)

col1, col2 = st.columns(2)

with col1:
    st.subheader("Barang Hilang")
    st.write("Cari barang yang pernah ditemukan.")
    st.button("Lihat Barang Hilang")

with col2:
    st.subheader("Barang Ditemukan")
    st.write("Laporkan barang yang ditemukan.")
    st.button("Lihat Barang Ditemukan")
