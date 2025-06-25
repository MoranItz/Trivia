using System;
using System.Collections.Generic;
using System.Diagnostics.Eventing.Reader;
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
        private const int CLOSEROOM_CODE = 10;
        private const int ROOMSTATE_CODE = 11;
        private const int LEAVEROOM_CODE = 12;
        private const int STARTGAME_CODE = 13;

        private const int ROOM_OPEN = 5;
        private const int ROOM_CLOSED = 5;
        private const int ROOM_STARTED = 5;

        private const uint ERROR_CODE = 69;
        private const uint FAIL_CODE = 105;

        private Communicator communicator;

        public class Status
        {
            public uint status { get; set; }
        }
        public class State
        {
            public uint status { get; set; }
            public bool hasGameBegan { get; set; }
            public List<string> players { get; set; }
            public uint questionCount { get; set; }
            public uint answerTimeout { get; set; }
        }

        public void update()
        {
            while(true)
            {
                Application.Current.Dispatcher.Invoke(() => {
                    RefreshData();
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
            ReturnToMain();
        }

        private void ReturnToMain()
        {
            refresh.Abort();
            MainWindow room = new MainWindow(communicator);
            room.WindowStartupLocation = WindowStartupLocation.Manual;
            room.Left = this.Left;
            room.Top = this.Top;
            this.Close();
            room.Show();
        }

        public async void RefreshData()
        {

            // Creating an object for the json to serialize
            var payloadObj = new { roomId = communicator.GetRoom() };

            // Creating the json string
            string jsonString = JsonSerializer.Serialize(payloadObj);

            // Encoding the JSON to send
            byte[] payload = Encoding.UTF8.GetBytes(jsonString);

            // Exchanging info with the server and recieving data
            byte[] response = await communicator.SendRequestAsync(ROOMSTATE_CODE, payload);

            if (response[0] == ERROR_CODE)
            {
                string json = Encoding.UTF8.GetString(response, 1, response.Length - 1);

                JsonDocument doc = null;

                try
                {
                    doc = JsonDocument.Parse(json);
                    string errorMsg = doc.RootElement.GetProperty("status").GetString();

                    MessageBox.Show(errorMsg, "Error");
                }
                catch
                {
                    MessageBox.Show("An unknown error occurred.", "Error");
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
                State playersResponse = JsonSerializer.Deserialize<State>(json);

                if (playersResponse.status == ROOM_OPEN)
                {
                    // Filling the DataGrid
                    UsersGrid.ItemsSource = playersResponse.players.Select(name => new { user = name }).ToList();

                    if(playersResponse.players.Contains(communicator.GetUser()) && BtnDelete.Visibility == Visibility.Visible && BtnStart.Visibility == Visibility.Visible)
                    {
                        BtnDelete.Visibility = Visibility.Hidden;
                        BtnStart.Visibility = Visibility.Hidden;
                    }

                    if (playersResponse.players.Count == 0)
                    {
                        MessageBox.Show("No players in room.");
                    }
                }
                else if (playersResponse.status == FAIL_CODE)
                {
                    MessageBox.Show("This room was closed. Sending to main menu.");
                    communicator.SetRoom(-1);
                    ReturnToMain();
                }
            }
        }

        private async void BtnClickDeleteRoom(object sender, RoutedEventArgs e)
        {
            // Creating an object for the json to serialize
            var payloadObj = new {  };

            // Creating the json string
            string jsonString = JsonSerializer.Serialize(payloadObj);

            // Encoding the JSON to send
            byte[] payload = Encoding.UTF8.GetBytes(jsonString);

            // Exchanging info with the server and recieving data
            byte[] response = await communicator.SendRequestAsync(CLOSEROOM_CODE, payload);

            // Getting the JSON part
            string json = Encoding.UTF8.GetString(response, 1, response.Length - 1);


            if (response[0] == ERROR_CODE)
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
                    MessageBox.Show("An unknown error occurred.", "Error");
                }
                finally
                {
                    doc?.Dispose();
                }
            }
            else
            {
                // Getting the highscores
                var closeResponse = JsonSerializer.Deserialize<Status>(json);

                uint status = closeResponse.status;

                if (status == FAIL_CODE)
                {
                    MessageBox.Show("You are not the room admin!", "Error");
                }
                else
                {
                    communicator.SetRoom(-1);
                    ReturnToMain();
                }
            }
        }

        private async void BtnClickStartGame(object sender, RoutedEventArgs e)
        {
            // Creating an object for the json to serialize
            var payloadObj = new { };

            // Creating the json string
            string jsonString = JsonSerializer.Serialize(payloadObj);

            // Encoding the JSON to send
            byte[] payload = Encoding.UTF8.GetBytes(jsonString);

            // Exchanging info with the server and recieving data
            byte[] response = await communicator.SendRequestAsync(STARTGAME_CODE, payload);

            // Getting the JSON part
            string json = Encoding.UTF8.GetString(response, 1, response.Length - 1);

            if (response[0] == ERROR_CODE)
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
                // Getting the highscores
                var startResponse = JsonSerializer.Deserialize<Status>(json);

                uint status = startResponse.status;

                if (status == ROOM_OPEN)
                {
                    MessageBox.Show("Game has been started!");
                }
                else if(status == ROOM_CLOSED)
                {
                    MessageBox.Show("The room is closed!", "Error");
                }
                else if (status == ROOM_STARTED)
                {
                    MessageBox.Show("The game has already started!");
                }
                else
                {
                    MessageBox.Show("An unknown error occurred.", "Error");
                }
            }
        }

        private void BtnLeaveRoom(object sender, RoutedEventArgs e)
        {
            MemberLeaveRoom();
        }

        private async void MemberLeaveRoom()
        {
            // Creating an object for the json to serialize
            var payloadObj = new { };

            // Creating the json string
            string jsonString = JsonSerializer.Serialize(payloadObj);

            // Encoding the JSON to send
            byte[] payload = Encoding.UTF8.GetBytes(jsonString);

            // Exchanging info with the server and recieving data
            byte[] response = await communicator.SendRequestAsync(LEAVEROOM_CODE, payload);

            // Getting the JSON part
            string json = Encoding.UTF8.GetString(response, 1, response.Length - 1);

            if (response[0] == ERROR_CODE)
            {
                json = Encoding.UTF8.GetString(response, 1, response.Length - 1);

                JsonDocument doc = null;

                try
                {
                    doc = JsonDocument.Parse(json);
                    string errorMsg = doc.RootElement.GetProperty("status").GetString();

                    MessageBox.Show("You are room admin! Please close the room to leave.", "Error");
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
                // Getting the highscores
                var closeResponse = JsonSerializer.Deserialize<Status>(json);

                uint status = closeResponse.status;

                if (status == FAIL_CODE)
                {
                    MessageBox.Show("You are not in the room!", "Error");
                }
                communicator.SetRoom(-1);
                ReturnToMain();
            }
        }
    }
}