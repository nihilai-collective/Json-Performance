
----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 372.901 | 0.0731085 | 517.611ms | 1997 | 160 | 2230.61 | 5107.22 | 0.00501766 | 6.60354 | 1(Win) | true |
| simdjson (reflection) | 327.037 | 0.0514415 | 604.595ms | 1997 | 30 | 269.223 | 5823.47 | 0.00629597 | 7.53822 | 2(Loss) | true |
| Glaze | 290.279 | 0.0458866 | 613.995ms | 1798 | 40 | 293.887 | 5907.1 | 0.00225722 | 8.49255 | 3(Loss) | true |
