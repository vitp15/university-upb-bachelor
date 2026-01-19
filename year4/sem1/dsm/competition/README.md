# Vadim Plamadeala 342C4

# DSM Competition

### Best 3 versions (checked on kaggle to be used for private leaderboard too):
You can see all versions used to obtain results in this zip, also on kaggle with full run history and logs
(they are all fully runned on kaggle)

| version | public score |
|---------|-------|
| 90 | 0.600000 |
| 72 | 0.592592 |
| 60 | 0.581818 |

### Version 60:
(SimSam SSL for pretrain, 5fold finetuning with 0.4 mixup and 224x224 image size)
(submission on version 60 with tresh 0.60 gived a score of 0.58 on public leaderboard)
On kaggle i runned this code, then a resume logic (to finish interrupted runs)
and finally i asked an ai to fast generate code to generate submissions on diferent treshs
I tested all versions and version with 0.60 tresh gived a score of 0.58 on public leaderboard
You can see full run on Kaggle too with all logs

### Version 72:
There I created an SimSam ResNet50 backbone model 
(trained on 45k images of unlabeled data) that i will use in future best version too (version 89 - 90)
(224x224, resnet50, 30 epochs, batch size 64, lr 0.03).

I then finetuned 5 folds using this backbone Mixup 0.4 and EMA (Exponential Moving Average)

I obtained 0.592592 score on public leaderboard using this version with 0.6 tresh.

### Version 89:
I used the resnet50 backbone from version 72 and then I finetuned 5 folds using this strategy:  
First 5 epochs train only the last layer (to dont forget information from backbone trained on 45k images)  
Then I unfreeze all layers and train for 40 more epochs with 5e-5 and using Asymmetric Loss.
Later in version 90 i will obtain the best score on public leaderbord using these 5 folds
They have a potential and confirmed it because in first phase it dont forget the backbone information, 
and in second phase it learns to classify better using all layers.


### Version 90:
In this version I only create submissions using multiple tresholds and 8 versions of image
augmentations (rotations, flips, crops). then I average the predictions.
I used models (all 5 folds) from version 89 there

Tresh 0.9 gived me the best score of 0.6 on public leaderboard
