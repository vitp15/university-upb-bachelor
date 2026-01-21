from django.core.management.base import BaseCommand
from the_game.models import Card

class Command(BaseCommand):
    help = 'Populează baza de date cu cele 52 de cărți'

    def handle(self, *args, **kwargs):
        Card.objects.all().delete()  
        created = 0
        for rank in range(2, 15):
            for suit in range(1, 5):
                obj, is_created = Card.objects.get_or_create(rank=rank, suit=suit)
                if is_created:
                    created += 1
        self.stdout.write(self.style.SUCCESS(f'Au fost adăugate {created} cărți.'))
