
----
### Random Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2354.96 | 0.0854994 | 9333.56ms | 728486 | 320 | 2.03588e+07 | 295011 | 0.145701 | 2.14514 | 10.7449 | 1.81816 | 0.00504256 | 0.0225545 | 9.49315e-06 | 1(Win) | true |
| simdjson (ondemand) | 1883.96 | 0.124817 | 5565.64ms | 728486 | 640 | 1.3559e+08 | 368765 | 0.125828 | 2.66524 | 11.3834 | 1.9378 | 0.00679999 | 0.0309521 | 5.95005e-05 | 2(Loss) | true |
