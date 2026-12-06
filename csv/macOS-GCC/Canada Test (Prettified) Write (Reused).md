
----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 5432.84 | 0.584412 | 7712.67ms | 6661989 | 80 | 3.73665e+09 | 1.16944e+06 | 0.324842 | 1(Win) | true |
| Glaze | 3744.92 | 0.268401 | 5241ms | 6661897 | 160 | 3.3174e+09 | 1.69651e+06 | 1.69717 | 2(Loss) | true |
| simdjson (reflection) | 314.652 | 1.20784 | 5787.95ms | 6661989 | 30 | 1.78438e+12 | 2.01917e+07 | 4.99595 | 3(Loss) | true |
