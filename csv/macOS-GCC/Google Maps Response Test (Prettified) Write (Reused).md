
----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 24397.5 | 0.519917 | 124.388ms | 31235 | 4890 | 197048 | 1220.95 | 0.423362 | 1(Win) | true |
| Glaze | 3306.55 | 0.26968 | 931.153ms | 31235 | 320 | 188878 | 9008.8 | 0.454951 | 2(Loss) | true |
| simdjson (reflection) | 339.931 | 0.0498772 | 8841.45ms | 31235 | 4890 | 9.34146e+06 | 87629.6 | 0.295448 | 3(Loss) | true |
