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
using static Client.Pages.Statistics;

namespace Client.Pages
{
    /// <summary>
    /// Interaction logic for JoinRoom.xaml
    /// </summary>
    public partial class JoinRoom : Window
    {

        Thread refresh;

        private const int GETROOMS_CODE = 4;
        private const int PLAYERSINROOM_CODE = 5;
        private const int JOINROOM_CODE = 8;

        private const uint ERROR_CODE = 69;
        private const uint FAIL_CODE = 105;

        private Communicator communicator;

        public class Room
        {
            public string name { get; set; }
            public int id { get; set; }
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
            refresh = new Thread(new ThreadStart(update));
            refresh.Start();
        }

        public void update()
        {
            while (true)
            {
                Application.Current.Dispatcher.Invoke(() => {
                    DisplayRooms();
                });
                Thread.Sleep(10000);
            }
        }

        private void BtnClickMainWindow(object sender, RoutedEventArgs e)
        {
            refresh.Abort();
            MainWindow room = new MainWindow(communicator);
            room.WindowStartupLocation = WindowStartupLocation.Manual;
            room.Left = this.Left;
            room.Top = this.Top;
            this.Close();
            room.Show();
        }

        private async void DisplayRooms()
        {
            RoomsGrid.Visibility = Visibility.Visible;

            // Creating an object for the json to serialize
            var payloadObj = new { };

            // Creating the json string
            string jsonString = JsonSerializer.Serialize(payloadObj);

            // Encoding the JSON to send
            byte[] payload = Encoding.UTF8.GetBytes(jsonString);

            // Exchanging info with the server and recieving data
            byte[] response = await communicator.SendRequestAsync(GETROOMS_CODE, payload);

            if (response[0] == ERROR_CODE)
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

                // Getting the rooms
                var r = JsonSerializer.Deserialize<GetRoomsResponse>(json);

                uint status = r.status;
                if(status == FAIL_CODE)
                {
                    MessageBox.Show("No rooms available at the moment.");
                }
                else
                {
                    // Filling the DataGrid
                    RoomsGrid.ItemsSource = r.rooms;

                    if (r.rooms.Count == 0)
                    {
                        MessageBox.Show("No rooms received.");
                    }
                }
            }
        }

        private async void BtnJoinRoom(object sender, RoutedEventArgs e)
        {
            if (int.TryParse(RoomId.Text, out int result))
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

                if (status == ERROR_CODE)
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
                else if(status == FAIL_CODE)
                {
                    MessageBox.Show("You Are Already In This Room!");
                }
                else
                {
                    WaitingRoom room = new WaitingRoom(communicator);
                    room.WindowStartupLocation = WindowStartupLocation.Manual;
                    room.Left = this.Left;
                    room.Top = this.Top;
                    this.Close();
                    room.Show();
                }
            }
            else
            {
                // Not a valid int
                MessageBox.Show("Not a valid number!");
            }
        }
    }
}
