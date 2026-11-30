
----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4293.47 | 0.0837182 | 9392.11ms | 6661989 | 320 | 4.91114e+08 | 1.47978e+06 | 0.101596 | 0.576619 | 1(Win) | true |
| Glaze | 3236 | 0.131174 | 6311.25ms | 6661897 | 160 | 1.0612e+09 | 1.96331e+06 | 0.161648 | 0.765059 | 2(Loss) | true |
| simdjson (reflection) | 422.459 | 0.95198 | 10678.6ms | 6661989 | 30 | 6.14915e+11 | 1.5039e+07 | 0.0784381 | 5.86024 | 3(Loss) | true |
