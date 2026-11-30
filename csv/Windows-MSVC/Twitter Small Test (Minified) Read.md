
----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1802.92 | 0.189123 | 155.44ms | 2889 | 2560 | 21383.1 | 1528.16 | 0.485857 | 1.66355 | 1(Win) | true |
| Glaze | 1651.42 | 0.123867 | 169.781ms | 2889 | 2560 | 10932.8 | 1668.36 | 0.234687 | 1.82186 | 2(Loss) | true |
| simdjson (ondemand) | 1416.54 | 0.101185 | 198.455ms | 2889 | 640 | 2478.87 | 1945 | 0.144393 | 2.1263 | 3(Loss) | true |
| Jsonifier (two-stage) | 1367.02 | 0.269152 | 205.072ms | 2889 | 4890 | 143897 | 2015.46 | 0.236584 | 2.20239 | 4(Loss) | true |
