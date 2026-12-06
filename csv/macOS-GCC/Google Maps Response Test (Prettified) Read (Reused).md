
----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2705.42 | 0.161445 | 975.539ms | 25388 | 1280 | 267207 | 8949.4 | 0.0559009 | 1(Win) | true |
| Jsonifier | 2676.83 | 0.306315 | 978.973ms | 25388 | 1280 | 982573 | 9045 | 0.827128 | 2(Loss) | true |
| simdjson (reflection) | 2383.81 | 0.289276 | 1102.73ms | 25388 | 160 | 138120 | 10156.8 | 0.125865 | 3(Loss) | true |
| Glaze | 1857.42 | 0.490042 | 1505.95ms | 25388 | 160 | 652864 | 13035.2 | 1.02927 | 4(Loss) | true |
| simdjson (ondemand) | 1571.71 | 0.535152 | 1689.71ms | 25388 | 40 | 271848 | 15404.8 | 0.0138504 | 5(Loss) | true |
