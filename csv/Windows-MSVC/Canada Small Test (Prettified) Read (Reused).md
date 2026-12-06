
----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1391.63 | 0.123988 | 1011.43ms | 11579 | 40 | 3871.79 | 7935 | 0.188679 | 1.77143 | 1(Win) | true |
| Jsonifier | 1307.86 | 0.3119 | 1041.98ms | 11579 | 1280 | 887695 | 8443.28 | 0.258412 | 1.88676 | 2(Loss) | true |
| simdjson (ondemand) | 426.465 | 0.0521549 | 2824.48ms | 11579 | 30 | 5471.26 | 25893.3 | 0.115994 | 5.79841 | 3(Loss) | true |
| Glaze | 373.015 | 0.169251 | 3216.21ms | 11579 | 2560 | 6.42676e+06 | 29603.6 | 0.280523 | 6.63056 | 4(Loss) | true |
