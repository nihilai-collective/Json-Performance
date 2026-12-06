
----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 21345.2 | 0.516419 | 141.353ms | 31235 | 4890 | 253979 | 1395.54 | 0.688332 | 1(Win) | true |
| Glaze | 2963.44 | 0.0814367 | 1010.58ms | 31235 | 4890 | 327674 | 10051.8 | 0.142942 | 2(Loss) | true |
| simdjson (reflection) | 341.508 | 0.0562703 | 8821.45ms | 31235 | 2560 | 6.16708e+06 | 87224.9 | 0.0569467 | 3(Loss) | true |
