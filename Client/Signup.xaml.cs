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
using static Client.Pages.JoinRoom;

namespace Client
{
    /// <summary>
    /// Interaction logic for Signup.xaml
    /// </summary>
    public partial class Signup : Window
    {
        private const int ERROR_CODE = 69;
        private const int SIGNUP_CODE = 2;
        private Communicator communicator;

        public Signup(Communicator communicator)
        {
            InitializeComponent();
            this.communicator = communicator;
        }

        private void BtnClickMainWindow(object sender, RoutedEventArgs e)
        {
            MainWindow room = new MainWindow(communicator);
            room.WindowStartupLocation = WindowStartupLocation.CenterScreen;
            this.Close();
            room.Show();
        }

        private async void BtnSubmitSignup(object sender, RoutedEventArgs e)
        {
            // Creating an object for the json to serialize
            var payloadObj = new { username = username.Text, password = password.Text, email = email.Text };

            // Creating the json string
            string jsonString = JsonSerializer.Serialize(payloadObj);

            // Encoding the JSON to send
            byte[] payload = Encoding.UTF8.GetBytes(jsonString);

            // Exchanging info with the server and recieving data
            byte[] response = await communicator.SendRequestAsync(SIGNUP_CODE, payload);

            if ((int)response[0] == ERROR_CODE)
            {
                MessageBox.Show("An error occured!");
            }
            else
            {
                // Getting the JSON part
                string json = Encoding.UTF8.GetString(response, 1, response.Length - 1);

                communicator.SetUser(username.Text);

            }
        }
    }
}
