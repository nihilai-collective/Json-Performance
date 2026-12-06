
----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2786.8 | 0.0832669 | 106.602ms | 2889 | 160 | 108.43 | 988.65 | 0.473837 | 0.864707 | 1(Win) | true |
| Jsonifier (two-stage) | 2287.89 | 0.095335 | 131.364ms | 2889 | 160 | 210.887 | 1204.24 | 0.159067 | 1.05777 | 2(Loss) | true |
| Glaze | 2267.6 | 0.0722713 | 129.062ms | 2889 | 160 | 123.371 | 1215.01 | 0.210459 | 1.06883 | 3(Loss) | true |
| simdjson (reflection) | 2163.03 | 0.184872 | 134.419ms | 2889 | 80 | 443.608 | 1273.75 | 0.121836 | 1.12152 | 4(Loss) | true |
| simdjson (ondemand) | 1224.03 | 0.0422408 | 235.353ms | 2889 | 320 | 289.284 | 2250.9 | 0.177253 | 1.99926 | 5(Loss) | true |
