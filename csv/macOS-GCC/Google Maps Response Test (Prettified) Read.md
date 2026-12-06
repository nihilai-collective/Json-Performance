
----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2600.91 | 0.204121 | 1016.05ms | 25388 | 2560 | 924320 | 9309 | 0.261427 | 1(Win) | true |
| Jsonifier (two-stage) | 2465.12 | 0.217607 | 1018.61ms | 25388 | 1280 | 584708 | 9821.8 | 0.0305536 | 2(Loss) | true |
| simdjson (reflection) | 2221.44 | 0.223865 | 1197.64ms | 25388 | 160 | 95253.9 | 10899.2 | 0 | 3(Loss) | true |
| Glaze | 1537.64 | 0.248074 | 1558.87ms | 25388 | 2560 | 3.90614e+06 | 15746.1 | 0.0247619 | 4(Loss) | true |
| simdjson (ondemand) | 1468.67 | 0.197857 | 1730.35ms | 25388 | 640 | 680917 | 16485.6 | 0.101803 | 5(Loss) | true |
