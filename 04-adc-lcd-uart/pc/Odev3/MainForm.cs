using System;
using System.Drawing;
using System.IO.Ports;
using System.Windows.Forms;

// Proje adin Odev3 degilse sadece asagidaki namespace satirini projenin adina gore degistir.
namespace Odev3
{
    public partial class MainForm : Form
    {
        // Seri port, kodda olusturuluyor (Toolbox'tan eklemene gerek yok)
        SerialPort serialPort1 = new SerialPort();

        // Karttan gelen karakterler satir tamamlanana kadar burada birikir
        string rxBuffer = "";

        public MainForm()
        {
            InitializeComponent();

            // Olaylari metodlara bagla (cift tiklama yerine)
            buttonBaglan.Click += ButtonBaglanClick;
            buttonYaziGonder.Click += ButtonYaziGonderClick;
            buttonSaatGonder.Click += ButtonSaatGonderClick;
            serialPort1.DataReceived += SerialPort1DataReceived;
            this.FormClosing += MainFormClosing;

            // Baslangic degerleri
            textBoxPort.Text = "COM3";                                // kendi COM numaranla degistir
            textBoxSaat.Text = DateTime.Now.ToString("HH:mm:ss");     // Windows saatini hazir yazar
            textBoxSicaklik.ReadOnly = true;                          // sicaklik kutusu sadece gosterim
        }

        // Bağlan / Bağlantıyı kes
        void ButtonBaglanClick(object sender, EventArgs e)
        {
            try
            {
                if (serialPort1.IsOpen)
                {
                    serialPort1.Close();
                    buttonBaglan.Text = "Bağlan";
                    return;
                }
                serialPort1.PortName = textBoxPort.Text;
                serialPort1.BaudRate = 9600;
                serialPort1.DataBits = 8;
                serialPort1.Parity = Parity.None;
                serialPort1.StopBits = StopBits.One;
                rxBuffer = "";
                serialPort1.Open();
                buttonBaglan.Text = "Bağlantıyı kes";
            }
            catch (Exception ex)
            {
                MessageBox.Show(ex.Message);
            }
        }

        // Yazı Gönder:  *metin\n
        void ButtonYaziGonderClick(object sender, EventArgs e)
        {
            if (!serialPort1.IsOpen)
            {
                MessageBox.Show("Önce bağlan.");
                return;
            }
            serialPort1.Write("*" + textBox1.Text + "\n");
        }

        // Saat Gönder:  #SS:DD:SN
        void ButtonSaatGonderClick(object sender, EventArgs e)
        {
            if (!serialPort1.IsOpen)
            {
                MessageBox.Show("Önce bağlan.");
                return;
            }
            if (textBoxSaat.Text.Length != 8)
            {
                MessageBox.Show("Saat SS:DD:SN biçiminde olmalı (örn. 12:23:56).");
                return;
            }
            serialPort1.Write("#" + textBoxSaat.Text);
        }

        // Karttan veri gelince (ayri bir thread'de calisir)
        // Kartin gonderdigi format:  T25.3\n
        void SerialPort1DataReceived(object sender, SerialDataReceivedEventArgs e)
        {
            try
            {
                rxBuffer += serialPort1.ReadExisting();

                int nl;
                while ((nl = rxBuffer.IndexOf('\n')) >= 0)
                {
                    string line = rxBuffer.Substring(0, nl).Trim('\r', ' ');
                    rxBuffer = rxBuffer.Substring(nl + 1);

                    if (line.StartsWith("T"))
                    {
                        string deger = line.Substring(1);
                        // Form elemanina baska thread'den dogrudan yazilamaz, BeginInvoke kullanilir
                        this.BeginInvoke(new MethodInvoker(delegate
                        {
                            textBoxSicaklik.Text = deger + " °C";
                        }));
                    }
                }
            }
            catch (Exception)
            {
                // Form kapanirken olusabilecek hatalari yoksay
            }
        }

        // Program kapanırken portu kapat
        void MainFormClosing(object sender, FormClosingEventArgs e)
        {
            if (serialPort1.IsOpen) serialPort1.Close();
        }
    }
}