
----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2465.77 | 0.469517 | 9736.17ms | 7351818 | 40 | 7.12932e+09 | 2.84343e+06 | 0.0357714 | 1.23253 | 1(Win) | true |
| Jsonifier | 2356.68 | 0.319886 | 10080.6ms | 7351818 | 80 | 7.24553e+09 | 2.97505e+06 | 0.0338535 | 1.2896 | 2(Loss) | true |
| simdjson (ondemand) | 1415.32 | 0.151282 | 7858.05ms | 7351818 | 30 | 1.68491e+09 | 4.95381e+06 | 0.153316 | 2.1474 | 3(Loss) | true |
| Glaze | 1185.8 | 0.338965 | 9330.88ms | 7351818 | 40 | 1.6067e+10 | 5.91265e+06 | 0.537114 | 2.5631 | 4(Loss) | true |
