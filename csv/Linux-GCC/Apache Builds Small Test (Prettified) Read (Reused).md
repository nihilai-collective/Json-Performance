
----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3322.01 | 0.103824 | 105.319ms | 3370 | 40 | 40.3564 | 967.45 | 0.00172277 | 0.724607 | 1(Win) | true |
| Jsonifier (two-stage) | 2898.88 | 0.0548363 | 120.591ms | 3370 | 80 | 29.5682 | 1108.66 | 0.160971 | 0.83388 | 2(Loss) | true |
| simdjson (reflection) | 2692.53 | 0.229198 | 129.566ms | 3370 | 4890 | 36599 | 1193.63 | 0.354646 | 0.898822 | 3(Loss) | true |
| simdjson (ondemand) | 2640.72 | 0.227011 | 130.553ms | 3370 | 40 | 305.331 | 1217.05 | 0.100069 | 0.916706 | 4(Loss) | true |
| Glaze | 2563.33 | 0.0343611 | 138.17ms | 3370 | 320 | 59.3931 | 1253.79 | 0.233245 | 0.94538 | 5(Loss) | true |
