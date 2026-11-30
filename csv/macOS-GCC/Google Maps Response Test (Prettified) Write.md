
----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 14525.1 | 1.33754 | 193.081ms | 31235 | 1280 | 963100 | 2050.8 | 2.10044 | 1(Win) | true |
| Glaze | 2542.51 | 0.567589 | 1193.06ms | 31235 | 640 | 2.83013e+06 | 11716 | 2.74919 | 2(Loss) | true |
| simdjson (reflection) | 290.481 | 0.75851 | 5336.96ms | 31235 | 160 | 9.68033e+07 | 102547 | 0.451382 | 3(Loss) | true |
