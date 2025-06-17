using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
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
        public Statistics()
        {
            InitializeComponent();

            StatsGrid.Visibility = Visibility.Visible;
            HighScoresGrid.Visibility = Visibility.Hidden;
        }

        private void BtnClickMainWindow(object sender, RoutedEventArgs e)
        {
            MainWindow room = new MainWindow();
            room.WindowStartupLocation = WindowStartupLocation.CenterScreen;
            this.Close();
            room.Show();
        }

        private void BtnHighScores(object sender, RoutedEventArgs e)
        {
            StatsGrid.Visibility = Visibility.Hidden;
            HighScoresGrid.Visibility = Visibility.Visible;
        }


        private void BtnPersonalStats(object sender, RoutedEventArgs e)
        {
            HighScoresGrid.Visibility = Visibility.Hidden;
            StatsGrid.Visibility = Visibility.Visible;
        }
    }
}
