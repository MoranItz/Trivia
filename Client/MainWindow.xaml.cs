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
using System.Windows.Navigation;
using System.Windows.Shapes;
using Client.Pages;

namespace Client
{
    /// <summary>
    /// Interaction logic for MainWindow.xaml
    /// </summary>
    public partial class MainWindow : Window
    {
        public const int ERROR_CODE = 69;
        public const int FAIL_CODE = 105;
        public const int LOGOUT_CODE = 3;
        private Communicator communicator;

        public class Status
        {
            public uint status { get; set; }
        }

        public MainWindow()
        {
            InitializeComponent();
            communicator = Communicator.Instance;
            Connect();
        }

        public MainWindow(Communicator communicator)
        {
            InitializeComponent();
            this.communicator = communicator;
            LoggedUser.Text = communicator.GetUser() == null ? "User: Not Connected!" : "User: " + communicator.GetUser();
        }

        private async void Connect()
        {
            try
            {
                await communicator.ConnectAsync("127.0.0.1", 8826);
            }
            catch (Exception ex)
            {
                MessageBox.Show("Connection failed: " + ex.Message, "Connection Error");
                this.Close();
            }
        }

        private void BtnClickCreateRoom(object sender, RoutedEventArgs e)
        {
            if (communicator.GetUser() != null)
            {
                CreateRoom room = new CreateRoom(communicator);
                room.WindowStartupLocation = WindowStartupLocation.Manual;
                room.Left = this.Left;
                room.Top = this.Top;
                this.Close();
                room.Show();
            }
            else
            {
                MessageBox.Show("User Not Connected", "Error");
            }
        }

        private void BtnClickJoinRoom(object sender, RoutedEventArgs e)
        {
            if (communicator.GetUser() != null && communicator.GetRoom() == -1)
            {
                JoinRoom room = new JoinRoom(communicator);
                room.WindowStartupLocation = WindowStartupLocation.Manual;
                room.Left = this.Left;
                room.Top = this.Top;
                this.Close();
                room.Show();
            }
            else if (communicator.GetRoom() != -1)
            {
                WaitingRoom room = new WaitingRoom(communicator);
                room.WindowStartupLocation = WindowStartupLocation.Manual;
                room.Left = this.Left;
                room.Top = this.Top;
                this.Close();
                room.Show();
            }
            else
            {
                MessageBox.Show("User Not Connected", "Error");
            }
        }

        private void BtnClickStatistics(object sender, RoutedEventArgs e)
        {
            if (communicator.GetUser() != null)
            {
                Statistics room = new Statistics(communicator);
                room.WindowStartupLocation = WindowStartupLocation.Manual;
                room.Left = this.Left;
                room.Top = this.Top;
                this.Close();
                room.Show();
            }
            else
            {
                MessageBox.Show("User Is Not Connected!", "Error");
            }
        }

        private void BtnClickLogin(object sender, RoutedEventArgs e)
        {
            if (communicator.GetUser() == null)
            {
                Login room = new Login(communicator);
                room.WindowStartupLocation = WindowStartupLocation.Manual;
                room.Left = this.Left;
                room.Top = this.Top;
                this.Close();
                room.Show();
            }
            else
            {
                MessageBox.Show("User Is Already Connected!", "Error");
            }
        }

        private void BtnClickSignup(object sender, RoutedEventArgs e)
        {
            if (communicator.GetUser() == null)
            {
                Signup room = new Signup(communicator);
                room.WindowStartupLocation = WindowStartupLocation.Manual;
                room.Left = this.Left;
                room.Top = this.Top;
                this.Close();
                room.Show();
            }
            else
            {
                MessageBox.Show("User Is Already Connected!", "Error");
            }
        }

        private void BtnClickExit(object sender, RoutedEventArgs e)
        {
            BtnClickLogout(sender, e);
            this.Close();
        }

        private async void BtnClickLogout(object sender, RoutedEventArgs e)
        {
            if(communicator.GetUser() == null)
            {
                MessageBox.Show("User Is Not Connected!", "Error");
            }
            else
            {
                // Creating an object for the json to serialize
                var payloadObj = new {  };

                // Creating the json string
                string jsonString = JsonSerializer.Serialize(payloadObj);

                // Encoding the JSON to send
                byte[] payload = Encoding.UTF8.GetBytes(jsonString);

                // Exchanging info with the server and recieving data
                byte[] response = await communicator.SendRequestAsync(LOGOUT_CODE, payload);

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
                else
                {
                    communicator.SetUser(null);
                    MainWindow room = new MainWindow(communicator);
                    room.WindowStartupLocation = WindowStartupLocation.Manual;
                    room.Left = this.Left;
                    room.Top = this.Top;
                    this.Close();
                    room.Show();
                }
            }
        }
    }
}
