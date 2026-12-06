
----
### Random Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 29989.4 | 0.100037 | 32.0184ms | 9255 | 320 | 27.739 | 294.312 | 0.142483 | 0.0753353 | 1(Win) | true |
| Glaze | 4051.02 | 0.387256 | 226.131ms | 9255 | 40 | 2847.61 | 2178.78 | 0.00879622 | 0.603976 | 2(Loss) | true |
| simdjson (reflection) | 593.549 | 0.0689344 | 1498.74ms | 9255 | 4890 | 513832 | 14870.3 | 0.181143 | 4.16407 | 3(Loss) | true |
