
----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 27836 | 0.156481 | 112.231ms | 31235 | 40 | 112.163 | 1070.12 | 0.103463 | 0.0866304 | 1(Win) | true |
| Glaze | 5456.16 | 0.0729746 | 560.676ms | 31235 | 80 | 1269.82 | 5459.52 | 0.0375632 | 0.45147 | 2(Loss) | true |
| simdjson (reflection) | 552.293 | 0.29634 | 5367.58ms | 31235 | 80 | 2.04369e+06 | 53935.2 | 0.0481132 | 4.48042 | 3(Loss) | true |
