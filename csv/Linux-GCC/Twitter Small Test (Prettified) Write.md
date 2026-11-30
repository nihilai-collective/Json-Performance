
----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16353.3 | 0.255084 | 27.5932ms | 4300 | 160 | 65.4653 | 250.762 | 0.0548027 | 0.135148 | 1(Win) | true |
| Glaze | 3718.99 | 0.036678 | 113.034ms | 4300 | 640 | 104.684 | 1102.66 | 0.00637701 | 0.648792 | 2(Loss) | true |
| simdjson (reflection) | 588.451 | 0.0942238 | 707.84ms | 4300 | 30 | 1293.48 | 6968.8 | 0.147541 | 4.18961 | 3(Loss) | true |
