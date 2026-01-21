"""
DataIngestor class there
"""

import logging
import pandas
import numpy

logger = logging.getLogger('my_logger')

class DataIngestor:
    """
    DataIngestor class
    """

    def __init__(self, csv_path: str, barrier = None):
        self.csv_data = pandas.read_csv(csv_path)
        logger.debug("csv data loaded to server")

        self.questions_best_is_min = [
            'Percent of adults aged 18 years and older who have an overweight classification',
            'Percent of adults aged 18 years and older who have obesity',
            'Percent of adults who engage in no leisure-time physical activity',
            'Percent of adults who report consuming fruit less than one time daily',
            'Percent of adults who report consuming vegetables less than one time daily'
        ]

        self.questions_best_is_max = [
            'Percent of adults who achieve at least 150 minutes a week of moderate-intensity '
            'aerobic physical activity or 75 minutes a week of vigorous-intensity aerobic '
            'activity (or an equivalent combination)',
            'Percent of adults who achieve at least 150 minutes a week of moderate-intensity '
            'aerobic physical activity or 75 minutes a week of vigorous-intensity aerobic physical'
            ' activity and engage in muscle-strengthening activities on 2 or more days a week',
            'Percent of adults who achieve at least 300 minutes a week of moderate-intensity '
            'aerobic physical activity or 150 minutes a week of vigorous-intensity aerobic '
            'activity (or an equivalent combination)',
            'Percent of adults who engage in muscle-strengthening '
            'activities on 2 or more days a week',
        ]
        if barrier:
            logger.debug("data_ingestor at barrier")
            barrier.wait()

    def states_mean(self, request):
        """
        Calculate the mean of the data for each state
        """
        question = request['question']
        data = self.csv_data[(self.csv_data['Question'] == question) &
                    (self.csv_data['YearStart'] >= 2011) &
                    (self.csv_data['YearEnd'] <= 2022)]
        states_mean = {}
        for row in data.itertuples():
            if row.LocationDesc in states_mean:
                states_mean[row.LocationDesc].append(row.Data_Value)
            else:
                states_mean[row.LocationDesc] = [row.Data_Value]
        for k, l in states_mean.items():
            states_mean[k] = sum(l) / len(l)
        return states_mean

    def state_mean(self, request):
        """
        Calculate the mean of the data for a specific state
        """
        question = request['question']
        state = request['state']
        mean = self.csv_data[(self.csv_data['Question'] == question) &
                    (self.csv_data['LocationDesc'] == state) &
                    (self.csv_data['YearStart'] >= 2011) &
                    (self.csv_data['YearEnd'] <= 2022)]['Data_Value'].mean()
        return {state: mean}

    def best5(self, request):
        """
        Calculate the best 5 states for a specific question
        """
        question = request['question']
        data = self.csv_data[(self.csv_data['Question'] == question) &
                    (self.csv_data['YearStart'] >= 2011) &
                    (self.csv_data['YearEnd'] <= 2022)]
        states_mean = {}
        for row in data.itertuples():
            if row.LocationDesc in states_mean:
                states_mean[row.LocationDesc].append(row.Data_Value)
            else:
                states_mean[row.LocationDesc] = [row.Data_Value]
        for k, l in states_mean.items():
            states_mean[k] = sum(l) / len(l)
        best5 = {k: states_mean[k] for k in sorted(states_mean,
                        key=states_mean.get, reverse=question in self.questions_best_is_max)[:5]}
        return best5

    def worst5(self, request):
        """
        Calculate the worst 5 states for a specific question
        """
        question = request['question']
        data = self.csv_data[(self.csv_data['Question'] == question) &
                    (self.csv_data['YearStart'] >= 2011) &
                    (self.csv_data['YearEnd'] <= 2022)]
        states_mean = {}
        for row in data.itertuples():
            if row.LocationDesc in states_mean:
                states_mean[row.LocationDesc].append(row.Data_Value)
            else:
                states_mean[row.LocationDesc] = [row.Data_Value]
        for k, l in states_mean.items():
            states_mean[k] = sum(l) / len(l)
        worst5 = {k: states_mean[k] for k in sorted(states_mean,
                        key=states_mean.get, reverse=question in self.questions_best_is_min)[:5]}
        return worst5

    def global_mean(self, request):
        """
        Calculate the global mean for a specific question
        """
        question = request['question']
        mean = self.csv_data[(self.csv_data['Question'] == question) &
                    (self.csv_data['YearStart'] >= 2011) &
                    (self.csv_data['YearEnd'] <= 2022)]['Data_Value'].mean()
        return {"global_mean": mean}

    def diff_from_mean(self, request):
        """
        Calculate the difference from the global mean for each state
        """
        question = request['question']
        data = self.csv_data[(self.csv_data['Question'] == question) &
                    (self.csv_data['YearStart'] >= 2011) &
                    (self.csv_data['YearEnd'] <= 2022)]
        mean = data['Data_Value'].mean()
        states_mean = {}
        for row in data.itertuples():
            if row.LocationDesc in states_mean:
                states_mean[row.LocationDesc].append(row.Data_Value)
            else:
                states_mean[row.LocationDesc] = [row.Data_Value]
        for k, l in states_mean.items():
            states_mean[k] = mean - sum(l) / len(l)
        return states_mean

    def state_diff_from_mean(self, request):
        """
        Calculate the difference from the global mean for a specific state
        """
        question = request['question']
        state = request['state']
        mean = self.csv_data[(self.csv_data['Question'] == question) &
                    (self.csv_data['LocationDesc'] == state) &
                    (self.csv_data['YearStart'] >= 2011) &
                    (self.csv_data['YearEnd'] <= 2022)]['Data_Value'].mean()
        global_mean = self.csv_data[(self.csv_data['Question'] == question) &
                    (self.csv_data['YearStart'] >= 2011) &
                    (self.csv_data['YearEnd'] <= 2022)]['Data_Value'].mean()
        return {state: global_mean - mean}

    def mean_by_category(self, request):
        """
        Calculate the mean of the data for each category
        """
        question = request['question']
        data = self.csv_data[(self.csv_data['Question'] == question) &
                    (self.csv_data['YearStart'] >= 2011) &
                    (self.csv_data['YearEnd'] <= 2022)]
        categories_mean = {}
        for row in data.itertuples():
            if (row.LocationDesc, row.StratificationCategory1,
                row.Stratification1) in categories_mean:
                categories_mean[row.LocationDesc, row.StratificationCategory1,
                                row.Stratification1].append(row.Data_Value)
            else:
                categories_mean[row.LocationDesc, row.StratificationCategory1,
                                row.Stratification1] = [row.Data_Value]

        final_categories_mean = {}
        for k, l in categories_mean.items():
            _, k2, k3 = k
            if (isinstance(k2, float) and numpy.isnan(k2)) or\
                (isinstance(k3, float) and numpy.isnan(k3)):
                continue
            final_categories_mean[str(k)] = sum(l) / len(l)
        return final_categories_mean

    def state_mean_by_category(self, request):
        """
        Calculate the mean of the data for each category for a specific state
        """
        question = request['question']
        state = request['state']
        data = self.csv_data[(self.csv_data['Question'] == question) &
                    (self.csv_data['LocationDesc'] == state) &
                    (self.csv_data['YearStart'] >= 2011) &
                    (self.csv_data['YearEnd'] <= 2022)]
        categories_mean = {}
        for row in data.itertuples():
            if (row.StratificationCategory1,
                row.Stratification1) in categories_mean:
                categories_mean[row.StratificationCategory1,
                                row.Stratification1].append(row.Data_Value)
            else:
                categories_mean[row.StratificationCategory1,
                                row.Stratification1] = [row.Data_Value]

        final_categories_mean = {str(k): sum(l) / len(l) for k, l in categories_mean.items()}
        return {state: final_categories_mean}
