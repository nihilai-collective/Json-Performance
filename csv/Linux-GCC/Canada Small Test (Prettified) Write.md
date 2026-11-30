
----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4652.72 | 0.256811 | 314.918ms | 14795 | 2560 | 155268 | 3032.55 | 0.0268127 | 0.527269 | 1(Win) | true |
| Glaze | 3196.99 | 0.190797 | 449.516ms | 14795 | 40 | 2836.3 | 4413.4 | 0.0897971 | 0.769838 | 2(Loss) | true |
| simdjson (reflection) | 460.936 | 0.244968 | 3044.24ms | 14795 | 320 | 1.79935e+06 | 30610.8 | 0.0627347 | 5.36643 | 3(Loss) | true |
