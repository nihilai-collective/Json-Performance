
----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13459.6 | 0.32851 | 745.717ms | 4300 | 40 | 40.0712 | 304.675 | 0.18292 | 0.432122 | 1.00349 | 0.139535 | 0.000232558 | 1.16279e-05 | 0 | 1(Win) | true |
| Glaze | 4048.26 | 0.240521 | 820.62ms | 4300 | 4890 | 29027.8 | 1012.98 | 0.307262 | 1.32233 | 3.03169 | 0.477221 | 0.000234128 | 5.0887e-05 | 3.15784e-05 | 2(Loss) | true |
| simdjson (reflection) | 522.497 | 0.0869872 | 1512.45ms | 4300 | 2560 | 119322 | 7848.46 | 0.0122222 | 9.871 | 34.1249 | 7.53861 | 0.0102487 | 0.000158249 | 7.71257e-05 | 3(Loss) | true |
