
----
### Random Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1094.42 | 0.298261 | 721.979ms | 8051 | 2560 | 1.12089e+06 | 7015.59 | 0.141068 | 2.24481 | 1(Win) | true |
| Jsonifier (two-stage) | 1054.49 | 0.137871 | 744.294ms | 8051 | 160 | 16124.2 | 7281.25 | 0.410327 | 2.33075 | 2(Loss) | true |
| Glaze | 769.764 | 0.444106 | 1016.04ms | 8051 | 1280 | 2.5117e+06 | 9974.53 | 0.0548572 | 3.20444 | 3(Loss) | true |
| simdjson (ondemand) | 662.479 | 0.361848 | 1183.93ms | 8051 | 640 | 1.12561e+06 | 11589.8 | 0.120131 | 3.71985 | 4(Loss) | true |
