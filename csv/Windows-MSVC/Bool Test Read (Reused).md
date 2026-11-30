
----
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 749.141 | 0.253678 | 118.501ms | 905 | 4890 | 41768 | 1152.09 | 0.00813392 | 3.23045 | 1(Win) | true |
| Glaze | 608.871 | 0.429231 | 154.902ms | 905 | 40 | 1480.77 | 1417.5 | 0.294811 | 3.99873 | 2(Loss) | true |
| simdjson (ondemand) | 170.779 | 0.0782407 | 520.023ms | 905 | 160 | 2501.57 | 5053.75 | 0.0247402 | 14.3818 | 3(Loss) | true |
