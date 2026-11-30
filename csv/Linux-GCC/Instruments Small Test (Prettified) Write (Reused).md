
----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 22914.4 | 0.240861 | 41.1798ms | 9249 | 30 | 25.7885 | 384.933 | 0.0953454 | 0.100353 | 1(Win) | true |
| Glaze | 3558.32 | 0.230014 | 252.093ms | 9249 | 2560 | 83224.1 | 2478.85 | 0.0272072 | 0.688081 | 2(Loss) | true |
| simdjson (reflection) | 506.487 | 0.327774 | 1752.01ms | 9249 | 4890 | 1.59335e+07 | 17415.1 | 0.157925 | 4.8804 | 3(Loss) | true |
