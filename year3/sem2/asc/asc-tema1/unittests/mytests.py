import unittest
from app.data_ingestor import DataIngestor
 
class TestFunctions(unittest.TestCase):
    def setUp(self):
        self.data_ingestor = DataIngestor("./unittests/test_data.csv")

    def test_states_mean(self):
        self.assertEqual(self.data_ingestor.states_mean({"question":"Percent of "
            "adults aged 18 years and older who have obesity"}),
                        {'Washington': 34.849999999999994, 'Connecticut': 29.2})

    def test_state_mean(self):
        self.assertEqual(self.data_ingestor.state_mean({"question": "Percent of "
            "adults aged 18 years and older who have obesity", "state": "Washington"}),
                        {'Washington': 34.849999999999994})

    def test_best5(self):
        self.assertEqual(self.data_ingestor.best5({"question": "Percent of "
            "adults aged 18 years and older who have obesity"}),
                        {'Connecticut': 29.2, 'Washington': 34.849999999999994})

    def test_worst5(self):
        self.assertEqual(self.data_ingestor.worst5({"question": "Percent of "
            "adults aged 18 years and older who have obesity"}),
                        {'Washington': 34.849999999999994, 'Connecticut': 29.2})

    def test_global_mean(self):
        self.assertEqual(self.data_ingestor.global_mean({"question": "Percent of "
            "adults aged 18 years and older who have obesity"}),
                        {'global_mean': 32.96666666666666})

    def test_diff_from_mean(self):
        self.assertEqual(self.data_ingestor.diff_from_mean({"question": "Percent of "
            "adults aged 18 years and older who have obesity"}),
                        {'Washington': -1.8833333333333329, 'Connecticut': 3.766666666666662})

    def test_state_diff_from_mean(self):
        self.assertEqual(self.data_ingestor.state_diff_from_mean({"question": "Percent of "
            "adults aged 18 years and older who have obesity", "state": "Washington"}),
                        {'Washington': -1.8833333333333329})

    def test_mean_by_category(self):
        self.assertEqual(self.data_ingestor.mean_by_category({"question": "Percent of "
            "adults aged 18 years and older who have obesity"}),
        {"('Washington', 'Income', '$75,000 or greater')": 34.849999999999994,
         "('Connecticut', 'Gender', 'Female')": 29.2})

    def test_state_mean_by_category(self):
        self.assertEqual(self.data_ingestor.state_mean_by_category({"question": "Percent of "
            "adults aged 18 years and older who have obesity", "state": "Washington"}),
                        {'Washington': {"('Income', '$75,000 or greater')": 34.849999999999994}})
