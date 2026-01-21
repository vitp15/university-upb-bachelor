from django import forms
from authApp.models import MyUser
from authApp.models import Title

class TitleForm(forms.ModelForm):
    class Meta:
        model = Title
        fields = ['name', 'color']

# class AvatarForm(forms.ModelForm):
#     class Meta:
#         model = MyUser
#         fields = ['avatar', 'frame_image']

# class ProfileInfoForm(forms.ModelForm):
#     class Meta:
#         model = MyUser
#         fields = ['first_name', 'last_name', 'title', 'card_skin']

# class CryptoForm(forms.ModelForm):
#     class Meta:
#         model = MyUser
#         fields = ['bitcoin', 'ethereum']