
----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1757.95 | 0.101192 | 532.328ms | 9378 | 80 | 2120.25 | 5087.5 | 0.196175 | 1.39957 | 1(Win) | true |
| Jsonifier (two-stage) | 1654.18 | 0.208619 | 542.732ms | 9378 | 4890 | 622118 | 5406.65 | 0.0188917 | 1.48733 | 2(Loss) | true |
| Glaze | 1263.81 | 0.146624 | 732.794ms | 9378 | 30 | 3229.89 | 7076.67 | 0.0471254 | 1.95143 | 3(Loss) | true |
| simdjson (ondemand) | 1008.32 | 0.162635 | 903.857ms | 9378 | 4890 | 1.01757e+06 | 8869.8 | 0.611362 | 2.44191 | 4(Loss) | true |
