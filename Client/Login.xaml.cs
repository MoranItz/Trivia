using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Text.Json;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Data;
using System.Windows.Documents;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Windows.Shapes;

namespace Client
{
    /// <summary>
    /// Interaction logic for Login.xaml
    /// </summary>
    public partial class Login : Window
    {
        private const int ERROR_CODE = 69;
        private const int FAIL_CODE = 105;
        private const int LOGIN_CODE = 1;
        private Communicator communicator;

        public class Status
        {
            public uint status { get; set; }
        }

        public Login(Communicator communicator)
        {
            InitializeComponent();
            this.communicator = communicator;
        }

        private void BtnClickMainWindow(object sender, RoutedEventArgs e)
        {
            MainWindow room = new MainWindow(communicator);
            room.WindowStartupLocation = WindowStartupLocation.Manual;
            room.Left = this.Left;
            room.Top = this.Top;
            this.Close();
            room.Show();
        }

        private async void BtnSubmitLogin(object sender, RoutedEventArgs e)
        {
            if(username.Text != null && password.Text != null &&
               username.Text.Length > 0 && password.Text.Length > 0)
            {
                // Creating an object for the json to serialize
                var payloadObj = new { username = username.Text, password = password.Text};

                // Creating the json string
                string jsonString = JsonSerializer.Serialize(payloadObj);

                // Encoding the JSON to send
                byte[] payload = Encoding.UTF8.GetBytes(jsonString);

                // Exchanging info with the server and recieving data
                byte[] response = await communicator.SendRequestAsync(LOGIN_CODE, payload);

                // Getting the JSON part
                string json = Encoding.UTF8.GetString(response, 1, response.Length - 1);

                var s = JsonSerializer.Deserialize<Status>(json);

                uint status = s.status;

                if (status == ERROR_CODE)
                {
                    json = Encoding.UTF8.GetString(response, 1, response.Length - 1);

                    JsonDocument doc = null;

                    try
                    {
                        doc = JsonDocument.Parse(json);
                        string errorMsg = doc.RootElement.GetProperty("status").GetString();

                        MessageBox.Show(errorMsg, "Error");
                    }
                    catch
                    {
                        MessageBox.Show("An unknown error occurred.");
                    }
                    finally
                    {
                        doc?.Dispose();
                    }
                }
                else if (status == FAIL_CODE)
                {
                    MessageBox.Show("User Doesn't Exist!", "Error");
                }
                else
                {

                    communicator.SetUser(username.Text);

                    BtnClickMainWindow(sender, e);
                }
            } else { MessageBox.Show("Please Fill In All Fields.", "Error"); }
        }
    }
}
