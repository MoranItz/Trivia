using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Net.Sockets;
using System.Text;
using System.Threading;
using System.Threading.Tasks;
using System.Windows;

namespace Client
{
    public class Communicator : IDisposable
    {
        private static Communicator _instance;

        // Adding a semaphoreslim that will make sure that only one request is sent at a time.
        private readonly SemaphoreSlim _sendLock = new SemaphoreSlim(1, 1);

        public static Communicator Instance
        {
            get
            {
                if (_instance == null)
                {
                    _instance = new Communicator();
                }
                return _instance;
            }
        }

        private TcpClient client;
        private NetworkStream stream;
        private string CurrentUser;
        private int CurrentRoomId = -1;
        private bool IsAdmin = false;

        public string GetUser()
        {
            return CurrentUser;
        }

        public void SetUser(string user)
        {
            CurrentUser = user;
        }

        public int GetRoom()
        {
            return CurrentRoomId;
        }

        public void SetRoom(int id)
        {
            CurrentRoomId = id;
        }

        public async Task ConnectAsync(string ip = "127.0.0.1", int port = 8826)
        {
            client = new TcpClient();
            await client.ConnectAsync(ip, port);
            stream = client.GetStream();
        }

        public async Task<byte[]> SendRequestAsync(byte requestCode, byte[] payload = null)
        {
            // Wait for the lock to be available, this will prevent multiple requests from being sent at the same time
            await _sendLock.WaitAsync();

            try
            {
                if (client == null || !client.Connected)
                    throw new InvalidOperationException("Not connected to server");

                // Get length of payload, 0 if its null
                int payloadLength = payload?.Length ?? 0;
                byte[] lengthBytes = BitConverter.GetBytes(payloadLength);

                // Creates a request message with the required length
                byte[] request = new byte[1 + 4 + payloadLength];
                request[0] = requestCode;
                Array.Copy(lengthBytes, 0, request, 1, 4);
                if (payloadLength > 0)
                    Array.Copy(payload, 0, request, 5, payloadLength);

                // Asynchronously send the request to the socket, so it wont freeze the ui
                await stream.WriteAsync(request, 0, request.Length);

                // Reading the first 5 bytes
                byte[] header = new byte[5];
                int read = await stream.ReadAsync(header, 0, 5);
                if (read < 5)
                    throw new Exception("Incomplete response header");

                // Getting the code and length
                byte responseCode = header[0];
                int responseLength = BitConverter.ToInt32(header, 1);

                // Getting the response
                byte[] responsePayload = new byte[responseLength];
                int totalRead = 0;
                while (totalRead < responseLength)
                {
                    int bytesRead = await stream.ReadAsync(responsePayload, totalRead, responseLength - totalRead);
                    if (bytesRead == 0)
                        throw new Exception("Disconnected before full response received");
                    totalRead += bytesRead;
                }

                // Creating the full response
                byte[] fullResponse = new byte[1 + responseLength];
                fullResponse[0] = responseCode;
                Array.Copy(responsePayload, 0, fullResponse, 1, responseLength);

                return fullResponse;
            }
            finally
            {
                // Releasing the lock to allow other requests to be sent again
                _sendLock.Release();
            }
        }


        public void Dispose()
        {
            stream?.Dispose();
            client?.Close();
        }
    }

}
