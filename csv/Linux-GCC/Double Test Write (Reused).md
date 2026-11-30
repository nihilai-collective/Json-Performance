
----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 929.279 | 0.318092 | 213.231ms | 1997 | 2560 | 108795 | 2049.42 | 0.380722 | 2.62891 | 1(Win) | true |
| simdjson (reflection) | 747.62 | 0.0476378 | 269.706ms | 1997 | 30 | 44.1793 | 2547.4 | 0.0758368 | 3.2765 | 2(Loss) | true |
| Glaze | 582.555 | 0.0908846 | 326.823ms | 1798 | 40 | 286.251 | 2943.43 | 0.0779178 | 4.21153 | 3(Loss) | true |
