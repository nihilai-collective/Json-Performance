
----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 16520.9 | 0.095875 | 3491.81ms | 466906 | 80 | 53418.8 | 26952.4 | 0.0816052 | 0.311981 | 1.63035 | 0.0987587 | 2.24885e-05 | 9.10247e-06 | 8.54026e-06 | 1(Win) | true |
| simdjson (stage-1) | 13801 | 0.0905209 | 3919.23ms | 466906 | 30 | 25589.4 | 32264.2 | 0.00568194 | 0.366698 | 1.93522 | 0.0728777 | 0.000137715 | 7.85312e-07 | 0 | 2(Loss) | true |
