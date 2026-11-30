
----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15852.6 | 1.26173 | 497.252ms | 78778 | 160 | 572090 | 4739.2 | 1.64722 | 1(Win) | true |
| Glaze | 3854.56 | 0.235916 | 1935.99ms | 78778 | 2560 | 5.41269e+06 | 19490.8 | 0.550039 | 2(Loss) | true |
| simdjson (reflection) | 400.942 | 0.236365 | 9554.84ms | 78778 | 640 | 1.25543e+08 | 187380 | 0.683474 | 3(Loss) | true |
