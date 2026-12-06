
----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1339.53 | 0.123795 | 5642.38ms | 124597 | 1280 | 1.54356e+07 | 88706.5 | 0.465918 | 1.84761 | 1(Win) | true |
| Jsonifier (two-stage) | 1301.54 | 0.227073 | 5774.09ms | 124597 | 320 | 1.37526e+07 | 91295.9 | 0.0661063 | 1.90154 | 2(Loss) | true |
| simdjson (ondemand) | 1290.87 | 0.26881 | 5750.58ms | 124597 | 320 | 1.95924e+07 | 92050 | 0.34441 | 1.91716 | 3(Loss) | true |
| Glaze | 1139.23 | 0.485658 | 6610.17ms | 124597 | 40 | 1.02638e+07 | 104302 | 1.05066 | 2.17237 | 4(Loss) | true |
