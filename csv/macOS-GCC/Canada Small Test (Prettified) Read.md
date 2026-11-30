
----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1400.21 | 0.361205 | 805.278ms | 11579 | 160 | 129833 | 7886.4 | 0.020284 | 1(Win) | true |
| Jsonifier (two-stage) | 1340.38 | 0.295558 | 941.117ms | 11579 | 320 | 189723 | 8238.4 | 0.502415 | 2(Loss) | true |
| simdjson (reflection) | 1269.38 | 0.466373 | 934.308ms | 11579 | 160 | 263357 | 8699.2 | 2.77883 | 3(Loss) | true |
| simdjson (ondemand) | 1121.85 | 0.300489 | 1091.17ms | 11579 | 160 | 139975 | 9843.2 | 0.0324992 | 4(Loss) | true |
| Glaze | 936.321 | 1.06659 | 1072.03ms | 11579 | 160 | 2.53169e+06 | 11793.6 | 0.88968 | 5(Loss) | true |
