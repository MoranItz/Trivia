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
        public const int HIGHSCORE_CODE = 6;
        public const int PERSONALSTATS_CODE = 7;
        public const int ERROR_CODE = 69;

        private Communicator communicator;

        public class HighScoreResponse
        {
            public uint status {  get; set; }
            public List<string> HighScores { get; set; }
        }

        public class HighScoreItem
        {
            public string Name { get; set; }
            public int Score { get; set; }
        }

        public Statistics(Communicator communicator)
        {
            InitializeComponent();

            StatsGrid.Visibility = Visibility.Visible;
            HighScoresGrid.Visibility = Visibility.Hidden;
            this.communicator = communicator;
        }

        private void BtnClickMainWindow(object sender, RoutedEventArgs e)
        {
            MainWindow room = new MainWindow(communicator);
            room.WindowStartupLocation = WindowStartupLocation.CenterScreen;
            this.Close();
            room.Show();
        }

        private async void BtnHighScores(object sender, RoutedEventArgs e)
        {
            StatsGrid.Visibility = Visibility.Hidden;
            HighScoresGrid.Visibility = Visibility.Visible;

            // HighScore doesnt need any info
            byte[] payload = { };

            // Exchanging info with the server and recieving data
            byte[] response = await communicator.SendRequestAsync(HIGHSCORE_CODE, payload);

            if ((int)response[0] == ERROR_CODE)
            {
                MessageBox.Show("An error occured!");
            } else {

                // Getting the JSON part
                string json = Encoding.UTF8.GetString(response, 1, response.Length - 1);

                // Getting the highscores
                HighScoreResponse scores = JsonSerializer.Deserialize<HighScoreResponse>(json);

                // Using list's select function to transform it's elements into a different one
                List<HighScoreItem> scoreItems = scores.HighScores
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


        private void BtnPersonalStats(object sender, RoutedEventArgs e)
        {
            HighScoresGrid.Visibility = Visibility.Hidden;
            StatsGrid.Visibility = Visibility.Visible;
        }
    }
}
