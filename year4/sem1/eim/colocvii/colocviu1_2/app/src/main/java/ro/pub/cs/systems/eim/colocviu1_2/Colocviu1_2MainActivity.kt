package ro.pub.cs.systems.eim.colocviu1_2

import android.content.ComponentName
import android.content.Intent
import android.content.IntentFilter
import android.os.Build
import android.os.Bundle
import android.widget.Button
import android.widget.EditText
import android.widget.TextView
import android.widget.Toast
import androidx.activity.enableEdgeToEdge
import androidx.activity.result.contract.ActivityResultContracts
import androidx.appcompat.app.AppCompatActivity
import androidx.core.view.ViewCompat
import androidx.core.view.WindowInsetsCompat
import androidx.core.text.isDigitsOnly
import kotlin.collections.map
import kotlin.text.toIntOrNull

class Colocviu1_2MainActivity : AppCompatActivity() {
    private var numbers: ArrayList<Number> = ArrayList()
    private var sum: Int? = null
    private lateinit var serviceBroadcastReciver: ServiceBroadcastReciver
    private lateinit var serviceIntentFilter: IntentFilter
    private val activityResultLauncher = registerForActivityResult(
        ActivityResultContracts.StartActivityForResult()
    ) { result ->
        if (result.resultCode == RESULT_OK) {
            val data: Intent? = result.data
            val resultVal = data?.getIntExtra("result", 0)
            sum = resultVal
            checkIfStartService()
            Toast.makeText(this, "Sum is $resultVal", Toast.LENGTH_SHORT).show()
        } else {
            Toast.makeText(
                this,
                "Error when computing sum",
                Toast.LENGTH_SHORT
            ).show()
        }
    }

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        enableEdgeToEdge()
        setContentView(R.layout.activity_practical_test01_2_main)
        ViewCompat.setOnApplyWindowInsetsListener(findViewById(R.id.main)) { v, insets ->
            val systemBars = insets.getInsets(WindowInsetsCompat.Type.systemBars())
            v.setPadding(systemBars.left, systemBars.top, systemBars.right, systemBars.bottom)
            insets
        }

        val add: Button = findViewById(R.id.add)
        add.setOnClickListener {
            val editText: EditText = findViewById(R.id.editText)
            if (editText.text.isDigitsOnly()) {
                val number: Number? = editText.text.toString().toIntOrNull()
                if (number != null) {
                    numbers.add(number)
                }
            }
            showTextCalcs()
        }

        val compute: Button = findViewById(R.id.compute)
        compute.setOnClickListener {
            val secondActivityIntent = Intent(this, Colocviu1_2SecondaryActivity::class.java)
            val text: TextView = findViewById(R.id.text)
            secondActivityIntent.putExtra("all_text", text.text.toString())
            activityResultLauncher.launch(secondActivityIntent)
        }

        serviceBroadcastReciver = ServiceBroadcastReciver(this)

        serviceIntentFilter = IntentFilter()
        serviceIntentFilter.addAction(Constants.ACTION_MSG)
    }

    override fun onSaveInstanceState(outState: Bundle) {
        super.onSaveInstanceState(outState)
        val text: TextView = findViewById(R.id.text)
        if (sum != null) {
            outState.putString("val", sum.toString())
        } else {
            outState.putString("val", text.text.toString())
        }
    }

    override fun onRestoreInstanceState(savedInstanceState: Bundle) {
        super.onRestoreInstanceState(savedInstanceState)
        val sumFromSaved = savedInstanceState.getString("val")
        numbers = sumFromSaved?.split(" + ")?.map { x ->
            x.toIntOrNull()
        } as ArrayList<Number>
        showTextCalcs()
    }

    fun showTextCalcs() {
        val text: TextView = findViewById(R.id.text)
        text.text = numbers.joinToString(" + ")
        sum = null
    }

    fun checkIfStartService() {
        if ((sum ?: 0) > Constants.PRAG) {
            val intent = Intent().apply {
                component = ComponentName(
                    "ro.pub.cs.systems.eim.colocviu1_2",
                    "ro.pub.cs.systems.eim.colocviu1_2.MyService"
                )
            }
            intent.putExtra("sum", sum ?: 0)

            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O) {
                startForegroundService(intent)
            } else {
                startService(intent)
            }
        }
    }

    override fun onResume() {
        super.onResume()

        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.TIRAMISU) {
            registerReceiver(serviceBroadcastReciver, serviceIntentFilter, RECEIVER_NOT_EXPORTED)
        } else {
            registerReceiver(serviceBroadcastReciver, serviceIntentFilter)
        }
    }

    override fun onPause() {
        unregisterReceiver(serviceBroadcastReciver)
        super.onPause()
    }

    override fun onDestroy() {
        val serviceIntent = Intent()
        serviceIntent.component = ComponentName(
            "ro.pub.cs.systems.eim.colocviu1_2",
            "ro.pub.cs.systems.eim.colocviu1_2.MyService"
        )
        stopService(serviceIntent)
        super.onDestroy()
    }
}