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
using static Client.Pages.Statistics;

namespace Client.Pages
{
    /// <summary>
    /// Interaction logic for JoinRoom.xaml
    /// </summary>
    public partial class JoinRoom : Window
    {
        private const int GETROOMS_CODE = 4;
        private const int PLAYERSINROOM_CODE = 5;
        private const int JOINROOM_CODE = 8;

        private const uint ERROR_CODE = 69;
        private const uint FAIL_CODE = 105;

        private Communicator communicator;

        public class Room
        {
            public string Name { get; set; }
            public int ID { get; set; }
        }

        public class GetRoomsResponse
        {
            public uint status { get; set; }
            public List<Room> rooms { get; set; }
        }

        public class GetPlayersResponse
        {
            public List<string> players { get; set; }
        }

        public class Status
        {
            public uint status { get; set; }
        }

        public JoinRoom(Communicator communicator)
        {
            InitializeComponent();
            this.communicator = communicator;
            UsersGrid.Visibility = Visibility.Collapsed;
            RoomsGrid.Visibility = Visibility.Visible;
            DisplayRooms();
        }

        private void BtnClickMainWindow(object sender, RoutedEventArgs e)
        {
            MainWindow room = new MainWindow(communicator);
            room.WindowStartupLocation = WindowStartupLocation.CenterScreen;
            this.Close();
            room.Show();
        }

        private async void DisplayRooms()
        {
            // Creating an object for the json to serialize
            var payloadObj = new { };

            // Creating the json string
            string jsonString = JsonSerializer.Serialize(payloadObj);

            // Encoding the JSON to send
            byte[] payload = Encoding.UTF8.GetBytes(jsonString);

            // Exchanging info with the server and recieving data
            byte[] response = await communicator.SendRequestAsync(GETROOMS_CODE, payload);

            // Getting the JSON part
            string json = Encoding.UTF8.GetString(response, 1, response.Length - 1);

            // Getting the rooms
            var r = JsonSerializer.Deserialize<GetRoomsResponse>(json);

            uint status = r.status;

            if (status == ERROR_CODE || status == FAIL_CODE)
            {
                json = Encoding.UTF8.GetString(response, 1, response.Length - 1);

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
                // Filling the DataGrid
                RoomsGrid.ItemsSource = r.rooms;

                if (r.rooms.Count == 0)
                {
                    MessageBox.Show("No valid scores received.");
                }
            }
        }

        private async void DisplayUsers()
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
                UsersGrid.ItemsSource = playersResponse.players;

                if (playersResponse.players.Count == 0)
                {
                    MessageBox.Show("No players in room.");
                }
            }
        }

        private async void BtnJoinRoom(object sender, RoutedEventArgs e)
        {
            if (uint.TryParse(RoomId.Text, out uint result))
            {
                communicator.SetRoom(result);

                // Creating an object for the json to serialize
                var payloadObj = new { roomId = communicator.GetRoom() };

                // Creating the json string
                string jsonString = JsonSerializer.Serialize(payloadObj);

                // Encoding the JSON to send
                byte[] payload = Encoding.UTF8.GetBytes(jsonString);

                // Exchanging info with the server and recieving data
                byte[] response = await communicator.SendRequestAsync(JOINROOM_CODE, payload);

                // Getting the JSON part
                string json = Encoding.UTF8.GetString(response, 1, response.Length - 1);

                var s = JsonSerializer.Deserialize<Status>(json);

                uint status = s.status;

                if (status == ERROR_CODE || status == FAIL_CODE)
                {
                    json = Encoding.UTF8.GetString(response, 1, response.Length - 1);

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
                    RoomsGrid.Visibility = Visibility.Collapsed;
                    UsersGrid.Visibility = Visibility.Visible;
                    DisplayUsers();
                }
            }
            else
            {
                // Not a valid int
                MessageBox.Show("Not a valid number!");
            }
        }

        private async void BtnClickRefreshRooms(object sender, RoutedEventArgs e)
        {
            // GetRooms doesnt need any info
            byte[] payload = { };

            // Exchanging info with the server and recieving data
            byte[] response = await communicator.SendRequestAsync(GETROOMS_CODE, payload);


            // Getting the JSON part
            string json = Encoding.UTF8.GetString(response, 1, response.Length - 1);

            // Getting the rooms
            var r = JsonSerializer.Deserialize<GetRoomsResponse>(json);

            uint status = r.status;

            if (status == ERROR_CODE || status == FAIL_CODE)
            {
                json = Encoding.UTF8.GetString(response, 1, response.Length - 1);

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
                // Filling the DataGrid
                RoomsGrid.ItemsSource = r.rooms;

                if (r.rooms.Count == 0)
                {
                    MessageBox.Show("No valid scores received.");
                }
            }
        }
    }
}
