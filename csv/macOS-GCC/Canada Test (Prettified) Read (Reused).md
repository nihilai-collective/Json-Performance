
----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 1525.21 | 0.743733 | 6261.87ms | 5373214 | 30 | 1.87312e+10 | 3.35974e+06 | 3.28263 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1281.74 | 1.19329 | 7083.36ms | 5373214 | 40 | 9.10365e+10 | 3.99791e+06 | 2.00941 | 2(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1272.91 | 0.845496 | 7035.01ms | 5373214 | 80 | 9.26807e+10 | 4.02567e+06 | 2.03084 | 2(Tie) | true |
| Jsonifier STATISTICAL TIE | 1191.18 | 1.56704 | 6671.28ms | 5373214 | 30 | 1.36332e+11 | 4.30188e+06 | 0.402905 | 4(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1180.9 | 0.808532 | 6847.92ms | 5373214 | 30 | 3.69284e+10 | 4.33933e+06 | 0.640239 | 4(Tie) | true |
