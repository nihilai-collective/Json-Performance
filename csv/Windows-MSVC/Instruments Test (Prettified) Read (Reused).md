
----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1971.96 | 0.158006 | 9012.47ms | 183677 | 4890 | 9.63328e+07 | 88829.6 | 0.104243 | 1.25504 | 1(Win) | true |
| Jsonifier (two-stage) | 1951.96 | 0.421839 | 9167.35ms | 183677 | 160 | 2.29287e+07 | 89739.4 | 0.131805 | 1.26787 | 2(Loss) | true |
| simdjson (ondemand) | 1447.02 | 0.168657 | 6351.55ms | 183677 | 640 | 2.66775e+07 | 121054 | 0.739082 | 1.71058 | 3(Loss) | true |
| Glaze | 1397.57 | 0.184875 | 6653.43ms | 183677 | 320 | 1.71819e+07 | 125338 | 0.124259 | 1.77104 | 4(Loss) | true |
