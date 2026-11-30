
----
### Marine IK Reverse Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1659.22 | 0.442405 | 1250.56ms | 18245 | 640 | 1.37752e+06 | 10486.7 | 0.0909715 | 1.48722 | 1(Win) | true |
| Jsonifier | 1423.88 | 0.0911761 | 1395.43ms | 18245 | 30 | 3724.14 | 12220 | 0.0817661 | 1.73219 | 2(Loss) | true |
| Glaze | 552.295 | 0.131267 | 3306.74ms | 18245 | 2560 | 4.37823e+06 | 31504.5 | 2.02232 | 4.47842 | 3(Loss) | true |
| simdjson (ondemand) | 371.547 | 0.560384 | 4915.63ms | 18245 | 160 | 1.10192e+07 | 46830.6 | 0.151037 | 6.65941 | 4(Loss) | true |
