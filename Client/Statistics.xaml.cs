using System;
using System.Collections.Generic;
using System.Linq;
using System.Security.Cryptography;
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

namespace Client.Pages
{
    /// <summary>
    /// Interaction logic for Statistics.xaml
    /// </summary>
    public partial class Statistics : Window
    {
        private const int HIGHSCORE_CODE = 6;
        private const int PERSONALSTATS_CODE = 7;

        private const uint ERROR_CODE = 69;
        private const uint FAIL_CODE = 105;

        private Communicator communicator;

        public class HighScoreResponse
        {
            public uint status {  get; set; }
            public List<string> highScore { get; set; }
        }

        public class HighScoreItem
        {
            public string Name { get; set; }
            public int Score { get; set; }
        }

        public class PersonalStatsResponse
        {
            public uint status { get; set; }
            public List<string> userStats { get; set; }
        }

        public Statistics(Communicator communicator)
        {
            InitializeComponent();

            StatsGrid.Visibility = Visibility.Hidden;
            HighScoresGrid.Visibility = Visibility.Hidden;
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

        private async void BtnHighScores(object sender, RoutedEventArgs e)
        {
            StatsGrid.Visibility = Visibility.Hidden;
            HighScoresGrid.Visibility = Visibility.Visible;

            var payloadObj = new { };

            string jsonString = JsonSerializer.Serialize(payloadObj);

            byte[] payload = Encoding.UTF8.GetBytes(jsonString);

            // Exchanging info with the server and recieving data
            byte[] response = await communicator.SendRequestAsync(HIGHSCORE_CODE, payload);

            // Getting the JSON part
            string json = Encoding.UTF8.GetString(response, 1, response.Length - 1);


            // Getting the highscores
            HighScoreResponse scores = JsonSerializer.Deserialize<HighScoreResponse>(json);

            uint status = scores.status;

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
            else {
                // Using list's select function to transform it's elements into a different type
                List<HighScoreItem> scoreItems = scores.highScore
                .Select(s =>
                {
                    var parts = s.Split(':');
                    if (parts.Length == 2 && int.TryParse(parts[1].Trim(), out int score))
                    {
                        return new HighScoreItem
                        {
                            Name = parts[0].Trim(),
                            Score = score
                        };
                }
                    return null;
                })
                .Where(item => item != null)
                .ToList();

                HighScoresGrid.ItemsSource = scoreItems;

                if (scoreItems.Count == 0)
                {
                    MessageBox.Show("No valid scores received.");
                }
            }
        }


        private async void BtnPersonalStats(object sender, RoutedEventArgs e)
        {
            HighScoresGrid.Visibility = Visibility.Hidden;
            StatsGrid.Visibility = Visibility.Visible;

            var payloadObj = new { };

            string jsonString = JsonSerializer.Serialize(payloadObj);

            byte[] payload = Encoding.UTF8.GetBytes(jsonString);

            byte[] response = await communicator.SendRequestAsync(PERSONALSTATS_CODE, payload);

            string json = Encoding.UTF8.GetString(response, 1, response.Length - 1);

            PersonalStatsResponse stats = JsonSerializer.Deserialize<PersonalStatsResponse>(json);
            uint status = stats.status;

            if (status == ERROR_CODE)
            {
                try
                {
                    using (JsonDocument doc = JsonDocument.Parse(json))
                    {
                        string errorMsg = doc.RootElement.GetProperty("status").GetString();
                        MessageBox.Show("Error: " + errorMsg);
                    }
                }
                catch
                {
                    MessageBox.Show("An unknown error occurred.");
                }
            }
            else
            {
                List<string> statList = stats.userStats;

                if (statList.Count == 4 &&
                    float.TryParse(statList[0], out float avgTime) &&
                    uint.TryParse(statList[1], out uint correct) &&
                    uint.TryParse(statList[2], out uint total) &&
                    uint.TryParse(statList[3], out uint score))
                {
                    UserText.Text = communicator.GetUser();
                    AvgTimeText.Text = avgTime.ToString("0.00");
                    CorrectText.Text = correct.ToString();
                    TotalText.Text = total.ToString();
                    ScoreText.Text = score.ToString();
                }
                else
                {
                    MessageBox.Show("Invalid data received from server.");
                }
            }
        }

    }
}
