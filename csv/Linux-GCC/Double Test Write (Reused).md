
----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1289.11 | 0.183298 | 160.191ms | 1997 | 4890 | 35859.1 | 1477.37 | 0.0399805 | 1.88721 | 1(Win) | true |
| simdjson (reflection) | 768.011 | 0.0502221 | 257.21ms | 1997 | 30 | 46.5299 | 2479.77 | 0.0161332 | 3.19185 | 2(Loss) | true |
| Glaze | 588.946 | 0.17072 | 300.022ms | 1798 | 4890 | 120811 | 2911.48 | 0.317373 | 4.16656 | 3(Loss) | true |
