
----
### Random Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 25454 | 0.174785 | 752.239ms | 9255 | 640 | 235.088 | 346.753 | 0.0171202 | 0.224708 | 0.92523 | 0.113344 | 0.00010805 | 9.45435e-06 | 4.72717e-06 | 1(Win) | true |
| Glaze | 5391 | 0.0586609 | 883.301ms | 9255 | 4890 | 4510.47 | 1637.22 | 0.050865 | 0.971125 | 4.47315 | 0.737007 | 0.000176282 | 1.61743e-05 | 3.95519e-06 | 2(Loss) | true |
| simdjson (reflection) | 524.951 | 0.127069 | 2419.34ms | 9255 | 2560 | 1.16852e+06 | 16813.5 | 0.179932 | 9.68228 | 38.1136 | 7.29851 | 0.0163638 | 0.000165367 | 9.45857e-05 | 3(Loss) | true |
