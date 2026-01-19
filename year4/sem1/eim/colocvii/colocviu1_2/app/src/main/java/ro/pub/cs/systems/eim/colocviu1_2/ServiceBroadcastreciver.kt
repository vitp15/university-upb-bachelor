package ro.pub.cs.systems.eim.colocviu1_2

import android.content.BroadcastReceiver
import android.content.Context
import android.content.Intent
import android.util.Log
import android.widget.Toast

class ServiceBroadcastReciver(private val context: Context) : BroadcastReceiver() {
    override fun onReceive(context: Context, intent: Intent) {
        val action = intent.action
        val data: String? = when (action) {
            Constants.ACTION_MSG -> intent.getStringExtra(Constants.DATA)
            else -> "Unknown action"
        }
        Toast.makeText(context, data, Toast.LENGTH_SHORT).show()
    }
}