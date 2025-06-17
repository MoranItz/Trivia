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
        public MainWindow()
        {
            InitializeComponent();
        }

        private void BtnClickCreateRoom(object sender, RoutedEventArgs e)
        {
            CreateRoom room = new CreateRoom();
            room.WindowStartupLocation = WindowStartupLocation.CenterScreen;
            this.Close();
            room.Show();
        }

        private void BtnClickJoinRoom(object sender, RoutedEventArgs e)
        {
            JoinRoom room = new JoinRoom();
            room.WindowStartupLocation = WindowStartupLocation.CenterScreen;
            this.Close();
            room.Show();
        }

        private void BtnClickStatistics(object sender, RoutedEventArgs e)
        {
            Statistics room = new Statistics();
            room.WindowStartupLocation = WindowStartupLocation.CenterScreen;
            this.Close();
            room.Show();
        }

        private void BtnClickExit(object sender, RoutedEventArgs e)
        {
            this.Close();
        }

        private void BtnClickLogin(object sender, RoutedEventArgs e)
        {
            Login room = new Login();
            room.WindowStartupLocation = WindowStartupLocation.CenterScreen;
            this.Close();
            room.Show();
        }

        private void BtnClickSignup(object sender, RoutedEventArgs e)
        {
            Signup room = new Signup();
            room.WindowStartupLocation = WindowStartupLocation.CenterScreen;
            this.Close();
            room.Show();
        }
    }
}
