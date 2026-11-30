
----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 4862.18 | 0.449633 | 8284.81ms | 6661989 | 160 | 5.52308e+09 | 1.30669e+06 | 0.927063 | 1(Win) | true |
| Glaze | 3780.29 | 0.56453 | 5272.29ms | 6661897 | 30 | 2.70047e+09 | 1.68063e+06 | 0.0177743 | 2(Loss) | true |
| simdjson (reflection) | 306.163 | 0.845171 | 6187.44ms | 6661989 | 30 | 9.22811e+11 | 2.07516e+07 | 4.19733 | 3(Loss) | true |
