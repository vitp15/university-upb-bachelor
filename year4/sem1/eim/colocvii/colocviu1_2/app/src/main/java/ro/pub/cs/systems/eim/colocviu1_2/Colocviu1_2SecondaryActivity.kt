package ro.pub.cs.systems.eim.colocviu1_2

import android.content.Intent
import android.os.Bundle
import androidx.activity.enableEdgeToEdge
import androidx.appcompat.app.AppCompatActivity
import androidx.core.view.ViewCompat
import androidx.core.view.WindowInsetsCompat

class Colocviu1_2SecondaryActivity : AppCompatActivity() {
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        val all_text = intent.getStringExtra("all_text")
        if (all_text != null) {
            val numbers = all_text.split(" + ").map {
                x -> x.toIntOrNull()
            }
            var sum = 0
            for (x in numbers) {
                sum += (x ?: 0)
            }
            val resultIntent = Intent()
            resultIntent.putExtra("result", sum)
            setResult(RESULT_OK, resultIntent)
        } else {
            val resultIntent = Intent()
            resultIntent.putExtra("result", "Text not recived")
            setResult(RESULT_CANCELED, resultIntent)
        }
        finish()
    }
}