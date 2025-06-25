using Client.Pages;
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
    /// Interaction logic for CreateRoom.xaml
    /// </summary>
    public partial class CreateRoom : Window
    {
        private const uint ERROR_CODE = 69;
        private const uint FAIL_CODE = 105;

        private const int CREATE_ROOM = 9;

        private Communicator communicator;

        public class Status
        {
            public uint status {  get; set; }
        }

        public CreateRoom(Communicator communicator)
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

        private async void BtnClickCreateRoom(object sender, RoutedEventArgs e)
        {
            // Validating input fields
            try
            {
                // Creating an object for the json to serialize
                var payloadObj = new { roomName = roomName.Text, maxUsers = uint.Parse(maxUsers.Text), questionCount = uint.Parse(questionCount.Text), answerTimeout = uint.Parse(answerTimeout.Text), roomId = uint.Parse(roomId.Text) };

                // Creating the json string
                string jsonString = JsonSerializer.Serialize(payloadObj);

                // Encoding the JSON to send
                byte[] payload = Encoding.UTF8.GetBytes(jsonString);

                // Exchanging info with the server and recieving data
                byte[] response = await communicator.SendRequestAsync(CREATE_ROOM, payload);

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
                    MessageBox.Show("A Room With The Same ID Exists!", "Error");
                }
                else
                {
                    communicator.SetRoom(int.Parse(roomId.Text));
                    WaitingRoom joinRoom = new WaitingRoom(communicator);
                    joinRoom.WindowStartupLocation = WindowStartupLocation.Manual;
                    joinRoom.Top = this.Top;
                    joinRoom.Left = this.Left;
                    this.Close();
                    joinRoom.Show();
                }
            }
            catch
            {
                MessageBox.Show("All Boxes Must Be Filled With Valid Values!", "Error");
                return;
            }

        }
    }
}
