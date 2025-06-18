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
        private Communicator communicator;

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
        }

        private async void Connect()
        {
            try
            {
                await communicator.ConnectAsync("127.0.0.1", 8826);
                MessageBox.Show("Connected to server!");
            }
            catch (Exception ex)
            {
                MessageBox.Show("Connection failed: " + ex.Message);
            }
        }

        private void BtnClickCreateRoom(object sender, RoutedEventArgs e)
        {
            if (communicator.GetUser() != null)
            {
                CreateRoom room = new CreateRoom(communicator);
                room.WindowStartupLocation = WindowStartupLocation.CenterScreen;
                this.Close();
                room.Show();
            }
            else
            {
                MessageBox.Show("User Not Connected");
            }
        }

        private void BtnClickJoinRoom(object sender, RoutedEventArgs e)
        {
            if (communicator.GetUser() != null)
            {
                JoinRoom room = new JoinRoom(communicator);
                room.WindowStartupLocation = WindowStartupLocation.CenterScreen;
                this.Close();
                room.Show();
            }
            else
            {
                MessageBox.Show("User Not Connected");
            }
        }

        private void BtnClickStatistics(object sender, RoutedEventArgs e)
        {
            if (communicator.GetUser() != null)
            {
                Statistics room = new Statistics(communicator);
                room.WindowStartupLocation = WindowStartupLocation.CenterScreen;
                this.Close();
                room.Show();
            }
            else
            {
                MessageBox.Show("User Not Connected");
            }
        }

        private void BtnClickLogin(object sender, RoutedEventArgs e)
        {
            if (communicator.GetUser() == null)
            {
                Login room = new Login(communicator);
                room.WindowStartupLocation = WindowStartupLocation.CenterScreen;
                this.Close();
                room.Show();
            }
            else
            {
                MessageBox.Show("User Is Already Connected");
            }
        }

        private void BtnClickSignup(object sender, RoutedEventArgs e)
        {
            if (communicator.GetUser() == null)
            {
                Signup room = new Signup(communicator);
                room.WindowStartupLocation = WindowStartupLocation.CenterScreen;
                this.Close();
                room.Show();
            }
            else
            {
                MessageBox.Show("User Is Already Connected");
            }
        }

        private void BtnClickExit(object sender, RoutedEventArgs e)
        {
            this.Close();
        }
    }
}
