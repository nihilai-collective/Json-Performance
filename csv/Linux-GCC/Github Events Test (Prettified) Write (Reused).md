
----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 18604.9 | 0.0956929 | 411.512ms | 78778 | 30 | 447.955 | 4038.1 | 0.0247703 | 0.132157 | 1(Win) | true |
| Glaze | 6034.26 | 0.309972 | 1258.83ms | 78778 | 320 | 476601 | 12450.3 | 0.205645 | 0.409382 | 2(Loss) | true |
| simdjson (reflection) | 704.06 | 0.108238 | 5493.07ms | 78778 | 640 | 8.53751e+06 | 106708 | 0.131125 | 3.51532 | 3(Loss) | true |
