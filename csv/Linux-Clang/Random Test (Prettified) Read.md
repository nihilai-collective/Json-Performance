
----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 15413.1 | 0.0362215 | 5238.93ms | 728486 | 640 | 170598 | 45074.5 | 0.0157785 | 0.328726 | 1.87508 | 0.114693 | 4.12242e-05 | 8.32205e-07 | 1.82313e-07 | 1(Win) | true |
| simdjson (stage-1) | 13609.6 | 0.05742 | 5797.5ms | 728486 | 320 | 274932 | 51047.5 | 0.0167335 | 0.372973 | 1.7744 | 0.0748855 | 6.91846e-05 | 7.80729e-06 | 4.85596e-06 | 2(Loss) | true |
