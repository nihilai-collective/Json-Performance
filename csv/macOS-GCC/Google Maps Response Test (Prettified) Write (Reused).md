
----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 18717.6 | 0.570643 | 165.353ms | 31235 | 4890 | 403292 | 1591.44 | 0.622186 | 1(Win) | true |
| Glaze | 2789.75 | 0.241612 | 1091.84ms | 31235 | 4890 | 3.2546e+06 | 10677.7 | 1.09123 | 2(Loss) | true |
| simdjson (reflection) | 272.568 | 1.38193 | 5541.34ms | 31235 | 80 | 1.82471e+08 | 109286 | 0.600919 | 3(Loss) | true |
