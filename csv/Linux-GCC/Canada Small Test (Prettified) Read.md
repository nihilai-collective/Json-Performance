
----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1872.62 | 0.0662735 | 616.029ms | 11579 | 30 | 458.189 | 5896.87 | 0.130408 | 1.3159 | 1(Win) | true |
| Jsonifier | 1855.72 | 0.126111 | 607.706ms | 11579 | 4890 | 275380 | 5950.56 | 0.26091 | 1.32791 | 2(Loss) | true |
| simdjson (reflection) | 1622.56 | 0.134729 | 687.387ms | 11579 | 2560 | 215232 | 6805.68 | 0.187638 | 1.51965 | 3(Loss) | true |
| simdjson (ondemand) | 1589.96 | 0.105496 | 733.871ms | 11579 | 4890 | 262511 | 6945.19 | 0.0408182 | 1.55087 | 4(Loss) | true |
| Glaze | 1398.58 | 0.302582 | 808.054ms | 11579 | 320 | 182644 | 7895.59 | 0.575708 | 1.76417 | 5(Loss) | true |
