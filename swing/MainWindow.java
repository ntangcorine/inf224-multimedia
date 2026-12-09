import javax.swing.*;
import java.awt.*;
import java.awt.event.ActionEvent;

/**
 * multimedia remote control.
 * creates a window
 */
public class MainWindow extends JFrame {
    private static final long serialVersionUID = 1L;
    private static final String SERVER_HOST= "127.0.0.1";
    private static final int SERVER_PORT = 3331;

    // Declare text area as instance variable so we can access it later
    private JTextArea textArea;
    private JTextField nameField;

    private Client client;

    //mt action variables, show, play, quit
    private ShowAction showAction;
    private PlayAction playAction;
    private QuitAction quitAction;
    private FindAction findAction;
    private ListAction listAction;
    private DeleteAction deleteAction;
    private SaveAction saveAction;
    private HelpAction helpAction;


    // My actions
    private class ShowAction extends AbstractAction {
        private static final long serialVersionUID = 1L;
        public ShowAction(){
            putValue(Action.NAME, "Show");
            putValue(Action.SHORT_DESCRIPTION, "Show something");
            putValue(Action.LONG_DESCRIPTION, "This action will show something interesting");
                }
        @Override
        public void actionPerformed(ActionEvent e) {
            String objectName = nameField.getText().trim();
            if (objectName.isEmpty()) {
                textArea.append("Please enter an object name before showing.\n");
                return;
            }
            sendCommand("show " + objectName);
            textArea.append("Show action performed!\n");
        }
    }

    private class ListAction extends AbstractAction {
        private static final long serialVersionUID = 1L;
        public ListAction() {
            putValue(Action.NAME, "List");
            putValue(Action.SHORT_DESCRIPTION, "List all objects and groups");
            putValue(Action.LONG_DESCRIPTION, "This action lists all multimedia objects and groups");
        }

        @Override
        public void actionPerformed(ActionEvent e) {
            sendCommand("list");
            textArea.append("List action performed!\n");
        }
    }

    private class DeleteAction extends AbstractAction {
        private static final long serialVersionUID = 1L;
        public DeleteAction() {
            putValue(Action.NAME, "Delete");
            putValue(Action.SHORT_DESCRIPTION, "Delete object or group");
            putValue(Action.LONG_DESCRIPTION, "This action deletes a multimedia object or a group by name");
        }

        @Override
        public void actionPerformed(ActionEvent e) {
            String objectName = nameField.getText().trim();
            if (objectName.isEmpty()) {
                textArea.append("Please enter a name before deleting.\n");
                return;
            }
            sendCommand("delete " + objectName);
            textArea.append("Delete action performed!\n");
        }
    }

    private class SaveAction extends AbstractAction {
        private static final long serialVersionUID = 1L;
        public SaveAction() {
            putValue(Action.NAME, "Save");
            putValue(Action.SHORT_DESCRIPTION, "Save to file");
            putValue(Action.LONG_DESCRIPTION, "This action saves multimedia data to the file in the input field");
        }

        @Override
        public void actionPerformed(ActionEvent e) {
            String fileName = nameField.getText().trim();
            if (fileName.isEmpty()) {
                textArea.append("Please enter a filename before saving.\n");
                return;
            }
            sendCommand("save " + fileName);
            textArea.append("Save action performed!\n");
        }
    }

    private class HelpAction extends AbstractAction {
        private static final long serialVersionUID = 1L;
        public HelpAction() {
            putValue(Action.NAME, "Help");
            putValue(Action.SHORT_DESCRIPTION, "Show available commands");
            putValue(Action.LONG_DESCRIPTION, "This action asks the server for command help");
        }

        @Override
        public void actionPerformed(ActionEvent e) {
            sendCommand("help");
            textArea.append("Help action performed!\n");
        }
    }

    private class PlayAction extends AbstractAction {
        private static final long serialVersionUID = 1L;
        public PlayAction(){
            putValue(Action.NAME, "Play");
            putValue(Action.SHORT_DESCRIPTION, "Play something");
            putValue(Action.LONG_DESCRIPTION, "This action will play something interesting");
        }
        @Override
        public void actionPerformed(ActionEvent e) {
            String objectName = nameField.getText().trim();
            if (objectName.isEmpty()) {
                textArea.append("Please enter an object name before playing.\n");
                return;
            }
            sendCommand("play " + objectName);
            textArea.append("Play action performed!\n");
        }
    }
    
    private class FindAction extends AbstractAction {
        private static final long serialVersionUID = 1L;
        public FindAction(){
            putValue(Action.NAME, "Find");
            putValue(Action.SHORT_DESCRIPTION, "Find something");
            putValue(Action.LONG_DESCRIPTION, "This action will find something interesting");
        }
        @Override
        public void actionPerformed(ActionEvent e) {
            String objectName = nameField.getText().trim();
            if (objectName.isEmpty()) {
                textArea.append("Please enter an object name before finding.\n");
                return;
            }
            sendCommand("find " + objectName);
            textArea.append("Find action performed!\n");
        }
    }

    private class QuitAction extends AbstractAction {
        private static final long serialVersionUID = 1L;
        public QuitAction(){
            putValue(Action.NAME, "Quit");
            putValue(Action.SHORT_DESCRIPTION, "Quit the application");
            putValue(Action.LONG_DESCRIPTION, "This action will quit the application");
        }
        @Override
        public void actionPerformed(ActionEvent e) {
            if (client != null) {
                try {
                    client.send("quit");
                    return;
                } catch (Exception ex) {
                    textArea.append("Error closing client connection: " + ex.getMessage() + "\n");
                }
            }
            System.exit(0);
        }
    }

    private void connectToServer() {
        try {
            if (client != null) {
                textArea.append("Already connected to server.\n");
                return;
            }
            client = new Client(SERVER_HOST, SERVER_PORT);
            textArea.append("Connected to server at " + SERVER_HOST + ":" + SERVER_PORT + "\n");
        } catch (Exception e) {
            textArea.append("Failed to connect to server: " + e.getMessage() + "\n");
        }
    }
    private void sendCommand(String command) {
        if (client == null) {
            textArea.append("Not connected to server. Please connect first.\n");
            return;
        }
        try {
            textArea.append("Sending command: " + command + "\n");
            String response = client.send(command);
            textArea.append("Server response: " + response + "\n");
        } catch (Exception e) {
            textArea.append("Failed to send command: " + e.getMessage() + "\n");
            client = null; 
        }
    }


    // the menu bar
    private JMenuBar createMenuBar() {
        JMenuBar menuBar = new JMenuBar();
        
        // Create "File" menu
        JMenu fileMenu = new JMenu("File");
        menuBar.add(fileMenu);

        fileMenu.add(new JMenuItem(showAction));
        fileMenu.add(new JMenuItem(playAction));
        fileMenu.add(new JMenuItem(findAction));
        fileMenu.add(new JMenuItem(listAction));
        fileMenu.add(new JMenuItem(deleteAction));
        fileMenu.add(new JMenuItem(saveAction));
        fileMenu.add(new JMenuItem(helpAction));
        fileMenu.add(new JMenuItem(quitAction));
        
        return menuBar;
    }
    
// the tool bar
    private JToolBar createToolBar() {
        JToolBar toolBar = new JToolBar();
        toolBar.setFloatable(false); 
        toolBar.add(new JButton(showAction));
        toolBar.add(new JButton(playAction));
        toolBar.add(new JButton(findAction));
        toolBar.add(new JButton(listAction));
        toolBar.add(new JButton(deleteAction));
        toolBar.add(new JButton(saveAction));
        toolBar.add(new JButton(helpAction));
        toolBar.add(new JButton(quitAction));
        return toolBar;
        
       
    }
    private JPanel createInputPanel() {
        JPanel inputPanel = new JPanel(new BorderLayout());
        inputPanel.setBorder(BorderFactory.createTitledBorder("Object Name")); 
        nameField = new JTextField("Enter object name here..."); 
        nameField.addActionListener(e-> showAction.actionPerformed(e));
        
        JLabel nameLabel = new JLabel("Object Name:");

        inputPanel.add(nameLabel, BorderLayout.WEST);
        inputPanel.add(nameField, BorderLayout.CENTER);
    
        
        return inputPanel;
    }

    /**
     * Constructor - builds the GUI
     */
    public MainWindow() {
        super("Multimedia Remote Control");
        textArea = new JTextArea(20, 40);  
        showAction = new ShowAction();
        playAction = new PlayAction();
        quitAction = new QuitAction();
        findAction = new FindAction();
        listAction = new ListAction();
        deleteAction = new DeleteAction();
        saveAction = new SaveAction();
        helpAction = new HelpAction();

        connectToServer();

        setJMenuBar(createMenuBar());
        add(createToolBar(), BorderLayout.NORTH);
        textArea.setEditable(false);   
        
        JScrollPane scrollPane = new JScrollPane(textArea);
        add(scrollPane, BorderLayout.CENTER);
        
        add(createInputPanel(), BorderLayout.SOUTH);
        

        JButton connectButton = new JButton("Connect");
        connectButton.addActionListener(e -> connectToServer());
        JPanel buttonPanel = new JPanel();
        buttonPanel.add(connectButton);
        add(buttonPanel, BorderLayout.EAST);
        
        
        setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        pack();  // Calculate optimal size
        setVisible(true);
    }
    
    /**
     * Main method - entry point
     */
    public static void main(String[] args) {
        SwingUtilities.invokeLater(() -> new MainWindow());
    }
}