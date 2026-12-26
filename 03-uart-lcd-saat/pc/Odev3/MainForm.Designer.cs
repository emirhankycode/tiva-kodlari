/*
 * Created by SharpDevelop.
 * User: EMİRHAN
 * Date: 2.12.2026
 * Time: 22:50
 * 
 * To change this template use Tools | Options | Coding | Edit Standard Headers.
 */
namespace Odev3
{
	partial class MainForm
	{
		/// <summary>
		/// Designer variable used to keep track of non-visual components.
		/// </summary>
		private System.ComponentModel.IContainer components = null;
		
		/// <summary>
		/// Disposes resources used by the form.
		/// </summary>
		/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		protected override void Dispose(bool disposing)
		{
			if (disposing) {
				if (components != null) {
					components.Dispose();
				}
			}
			base.Dispose(disposing);
		}
		
		/// <summary>
		/// This method is required for Windows Forms designer support.
		/// Do not change the method contents inside the source code editor. The Forms designer might
		/// not be able to load this method if it was changed manually.
		/// </summary>
		private void InitializeComponent()
		{
			this.textBoxPort = new System.Windows.Forms.TextBox();
			this.buttonBaglan = new System.Windows.Forms.Button();
			this.textBox1 = new System.Windows.Forms.TextBox();
			this.buttonYaziGonder = new System.Windows.Forms.Button();
			this.textBoxSaat = new System.Windows.Forms.TextBox();
			this.buttonSaatGonder = new System.Windows.Forms.Button();
			this.textBoxSicaklik = new System.Windows.Forms.TextBox();
			this.sıcaklık = new System.Windows.Forms.Label();
			this.SuspendLayout();
			// 
			// textBoxPort
			// 
			this.textBoxPort.Location = new System.Drawing.Point(175, 53);
			this.textBoxPort.Name = "textBoxPort";
			this.textBoxPort.Size = new System.Drawing.Size(159, 22);
			this.textBoxPort.TabIndex = 0;
			// 
			// buttonBaglan
			// 
			this.buttonBaglan.Location = new System.Drawing.Point(175, 94);
			this.buttonBaglan.Name = "buttonBaglan";
			this.buttonBaglan.Size = new System.Drawing.Size(159, 50);
			this.buttonBaglan.TabIndex = 1;
			this.buttonBaglan.Text = "Bağlan";
			this.buttonBaglan.UseVisualStyleBackColor = true;
			// 
			// textBox1
			// 
			this.textBox1.Location = new System.Drawing.Point(175, 191);
			this.textBox1.Name = "textBox1";
			this.textBox1.Size = new System.Drawing.Size(159, 22);
			this.textBox1.TabIndex = 2;
			// 
			// buttonYaziGonder
			// 
			this.buttonYaziGonder.Location = new System.Drawing.Point(175, 234);
			this.buttonYaziGonder.Name = "buttonYaziGonder";
			this.buttonYaziGonder.Size = new System.Drawing.Size(159, 58);
			this.buttonYaziGonder.TabIndex = 3;
			this.buttonYaziGonder.Text = "Yazı Gönder";
			this.buttonYaziGonder.UseVisualStyleBackColor = true;
			// 
			// textBoxSaat
			// 
			this.textBoxSaat.Location = new System.Drawing.Point(175, 329);
			this.textBoxSaat.Name = "textBoxSaat";
			this.textBoxSaat.Size = new System.Drawing.Size(159, 22);
			this.textBoxSaat.TabIndex = 4;
			// 
			// buttonSaatGonder
			// 
			this.buttonSaatGonder.Location = new System.Drawing.Point(175, 372);
			this.buttonSaatGonder.Name = "buttonSaatGonder";
			this.buttonSaatGonder.Size = new System.Drawing.Size(159, 57);
			this.buttonSaatGonder.TabIndex = 5;
			this.buttonSaatGonder.Text = "Saat Gönder";
			this.buttonSaatGonder.UseVisualStyleBackColor = true;
			// 
			// textBoxSicaklik
			// 
			this.textBoxSicaklik.Location = new System.Drawing.Point(461, 53);
			this.textBoxSicaklik.Name = "textBoxSicaklik";
			this.textBoxSicaklik.Size = new System.Drawing.Size(168, 22);
			this.textBoxSicaklik.TabIndex = 6;
			// 
			// sıcaklık
			// 
			this.sıcaklık.Location = new System.Drawing.Point(503, 27);
			this.sıcaklık.Name = "sıcaklık";
			this.sıcaklık.Size = new System.Drawing.Size(100, 23);
			this.sıcaklık.TabIndex = 7;
			this.sıcaklık.Text = "sıcaklık";
			// 
			// MainForm
			// 
			this.AutoScaleDimensions = new System.Drawing.SizeF(8F, 16F);
			this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
			this.ClientSize = new System.Drawing.Size(737, 445);
			this.Controls.Add(this.sıcaklık);
			this.Controls.Add(this.textBoxSicaklik);
			this.Controls.Add(this.buttonSaatGonder);
			this.Controls.Add(this.textBoxSaat);
			this.Controls.Add(this.buttonYaziGonder);
			this.Controls.Add(this.textBox1);
			this.Controls.Add(this.buttonBaglan);
			this.Controls.Add(this.textBoxPort);
			this.Name = "MainForm";
			this.Text = "Odev3";
			this.ResumeLayout(false);
			this.PerformLayout();
		}
		private System.Windows.Forms.Label sıcaklık;
		private System.Windows.Forms.TextBox textBoxSicaklik;
		private System.Windows.Forms.Button buttonSaatGonder;
		private System.Windows.Forms.TextBox textBoxSaat;
		private System.Windows.Forms.Button buttonYaziGonder;
		private System.Windows.Forms.TextBox textBox1;
		private System.Windows.Forms.Button buttonBaglan;
		private System.Windows.Forms.TextBox textBoxPort;
	}
}
