
----
### Random Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1811.66 | 0.0867644 | 5976.85ms | 728486 | 80 | 8.85648e+06 | 383481 | 0.25457 | 1.67747 | 1(Win) | true |
| Jsonifier (two-stage) | 1513.12 | 0.0294668 | 6888.78ms | 728486 | 640 | 1.17151e+07 | 459144 | 0.181869 | 2.00851 | 2(Loss) | true |
| Glaze | 1260.87 | 0.0468217 | 8056.64ms | 728486 | 320 | 2.12983e+07 | 550998 | 0.129031 | 2.41041 | 3(Loss) | true |
| simdjson (ondemand) | 1127.3 | 0.0468854 | 8866.77ms | 728486 | 640 | 5.34345e+07 | 616287 | 0.190462 | 2.69594 | 4(Loss) | true |
