
----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 16485.1 | 0.0119035 | 4377.24ms | 631514 | 4890 | 92478.7 | 36533.6 | 0.038044 | 0.306809 | 1.63181 | 0.0839744 | 1.33713e-05 | 3.80331e-06 | 3.2133e-06 | 1(Win) | true |
| simdjson (stage-1) | 15389.2 | 0.0246209 | 4627.92ms | 631514 | 640 | 59418.2 | 39135.1 | 0.00775298 | 0.328688 | 1.78296 | 0.0659448 | 3.19074e-05 | 8.06593e-07 | 2.30102e-07 | 2(Loss) | true |
