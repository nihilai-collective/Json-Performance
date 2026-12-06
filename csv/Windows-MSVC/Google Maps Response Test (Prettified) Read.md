
----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2144.78 | 0.321083 | 1154.51ms | 25388 | 1280 | 1.68166e+06 | 11288.8 | 0.0845027 | 1.15072 | 1(Win) | true |
| Jsonifier (two-stage) | 2023.49 | 0.184432 | 1220.03ms | 25388 | 4890 | 2.38142e+06 | 11965.4 | 0.139618 | 1.22019 | 2(Loss) | true |
| Glaze | 1292.85 | 0.148082 | 1874.32ms | 25388 | 40 | 30762.8 | 18727.5 | 0.200642 | 1.91137 | 3(Loss) | true |
| simdjson (ondemand) | 1177.08 | 0.116276 | 2089.15ms | 25388 | 4890 | 2.79729e+06 | 20569.5 | 0.447586 | 2.1002 | 4(Loss) | true |
