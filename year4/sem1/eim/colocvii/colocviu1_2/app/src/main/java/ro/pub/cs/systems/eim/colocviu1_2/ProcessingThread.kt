package ro.pub.cs.systems.eim.colocviu1_2

import android.annotation.SuppressLint
import android.content.Context
import android.content.Intent
import android.icu.text.SimpleDateFormat
import android.os.Process
import android.util.Log
import java.util.Date

class ProcessingThread(
    private val context: Context,
    private val sum: Int
) : Thread() {

    @Volatile
    var isRunning = true

    override fun run() {
        Log.d(
            Constants.TAG,
            "Thread.run() was invoked, PID: ${Process.myPid()} TID: ${Process.myTid()}"
        )
        while (isRunning) {
            sendMessage()
            sleepThread()
        }
    }

    private fun sleepThread() {
        try {
            sleep(Constants.SLEEP_TIME)
        } catch (e: InterruptedException) {
            e.printStackTrace()
        }
    }

    @SuppressLint("SimpleDateFormat")
    private fun sendMessage() {
        val intent = Intent()

        intent.action = Constants.ACTION_MSG
        intent.putExtra(Constants.DATA, SimpleDateFormat("dd/M/yyyy hh:mm:ss").format(Date()) + " sum is $sum")
        intent.setPackage(context.packageName)
        context.sendBroadcast(intent)
    }

    fun stopThread() {
        isRunning = false
    }
}