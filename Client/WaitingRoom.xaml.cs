using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Text.Json;
using System.Threading;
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
    /// Interaction logic for WaitingRoom.xaml
    /// </summary>
    public partial class WaitingRoom : Window
    {

        Thread refresh;

        private const int PLAYERSINROOM_CODE = 5;

        private const uint ERROR_CODE = 69;
        private const uint FAIL_CODE = 105;

        private Communicator communicator;

        public void update()
        {
            while(true)
            {
                Application.Current.Dispatcher.Invoke(() => {
                    DisplayUsers();
                });
                Thread.Sleep(3000);
            }
        }

        public WaitingRoom(Communicator communicator)
        {
            InitializeComponent();
            this.communicator = communicator;
            refresh = new Thread(new ThreadStart(update));
            refresh.Start();
            
        }

        private void BtnClickMainWindow(object sender, RoutedEventArgs e)
        {
            refresh.Abort();
            MainWindow room = new MainWindow(communicator);
            room.WindowStartupLocation = WindowStartupLocation.CenterScreen;
            this.Close();
            room.Show();
        }

        public async void DisplayUsers()
        {

            // Creating an object for the json to serialize
            var payloadObj = new { roomId = communicator.GetRoom() };

            // Creating the json string
            string jsonString = JsonSerializer.Serialize(payloadObj);

            // Encoding the JSON to send
            byte[] payload = Encoding.UTF8.GetBytes(jsonString);

            // Exchanging info with the server and recieving data
            byte[] response = await communicator.SendRequestAsync(PLAYERSINROOM_CODE, payload);

            if ((int)response[0] == ERROR_CODE)
            {
                string json = Encoding.UTF8.GetString(response, 1, response.Length - 1);

                JsonDocument doc = null;

                try
                {
                    doc = JsonDocument.Parse(json);
                    string errorMsg = doc.RootElement.GetProperty("status").GetString();

                    MessageBox.Show("Error: " + errorMsg);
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

                // Getting the JSON part
                string json = Encoding.UTF8.GetString(response, 1, response.Length - 1);

                // Getting the highscores
                GetPlayersResponse playersResponse = JsonSerializer.Deserialize<GetPlayersResponse>(json);

                // Filling the DataGrid
                UsersGrid.ItemsSource = playersResponse.players.Select(name => new { user = name }).ToList();

                if (playersResponse.players.Count == 0)
                {
                    MessageBox.Show("No players in room.");
                }
            }
        }

        private void BtnClickDeleteRoom(object sender, RoutedEventArgs e)
        {

        }

        private void BtnClickStartGame(object sender, RoutedEventArgs e)
        {
            MessageBox.Show("Work in progress");
        }
    }
}