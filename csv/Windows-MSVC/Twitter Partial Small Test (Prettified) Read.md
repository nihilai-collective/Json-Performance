
----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 6081.16 | 0.21448 | 65.4977ms | 3808 | 320 | 524.98 | 597.188 | 0.157233 | 0.386855 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 6030.67 | 0.47293 | 65.3119ms | 3808 | 640 | 5190.83 | 602.188 | 0.103896 | 0.387697 | 1(Tie) | true |
| simdjson (ondemand) | 3639.55 | 0.143219 | 105.037ms | 3808 | 320 | 653.507 | 997.812 | 0.0313283 | 0.659431 | 3(Loss) | true |
| Glaze | 2981.3 | 0.177063 | 128.993ms | 3808 | 320 | 1488.64 | 1218.12 | 0.102512 | 0.810153 | 4(Loss) | true |
