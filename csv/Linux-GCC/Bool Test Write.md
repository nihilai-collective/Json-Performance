
----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2154.69 | 0.165774 | 759.871ms | 905 | 2560 | 1128.77 | 400.557 | 0.379469 | 2.57262 | 9.53812 | 1.42983 | 0.00333434 | 8.50311e-05 | 4.14365e-05 | 1(Win) | true |
| simdjson (reflection) | 256.323 | 0.0382598 | 1060.81ms | 905 | 4890 | 8115.5 | 3367.14 | 0.0151068 | 19.9584 | 95.1249 | 21.1437 | 0.0542806 | 0.00017083 | 4.18037e-05 | 2(Loss) | true |
| Glaze | 197.754 | 0.0656933 | 1162.93ms | 905 | 1280 | 10522 | 4364.39 | 0.102209 | 25.769 | 111.054 | 23.5105 | 0.0891428 | 0.000209772 | 6.3018e-05 | 3(Loss) | true |
