from django.db import models
from django.contrib.auth.models import AbstractUser

class Title(models.Model):
    COLORS = [
        ('white',  'Alb'),
        ('green',  'Verde'),
        ('blue',   'Albastru'),
        ('violet', 'Violet'),
        ('red',    'Roșu'),
    ]
    name  = models.CharField(max_length=50)
    color = models.CharField(max_length=6, choices=COLORS, default='white')

    def __str__(self):
        return self.name
    
    @property
    def css_class(self):
        return f"title-{self.color}"

# class CardSkin(models.Model):
#     slug = models.SlugField(unique=True)
#     preview = models.ImageField(upload_to='cards/skins/')
#     def __str__(self):
#         return self.slug

class MyUser(AbstractUser):
    # avatar        = models.ImageField(upload_to='avatars/', default='avatars/default.png')
    # frame_image   = models.ImageField(upload_to='frames/', blank=True, null=True)
    # title         = models.ForeignKey(Title, on_delete=models.SET_NULL, null=True, blank=True)
    # # bitcoin       = models.DecimalField(max_digits=12, decimal_places=8, default=0)
    # # ethereum      = models.DecimalField(max_digits=12, decimal_places=8, default=0)
    # card_skin     = models.ForeignKey(CardSkin, on_delete=models.SET_NULL, null=True, blank=True)

    def __str__(self):
        return self.username
