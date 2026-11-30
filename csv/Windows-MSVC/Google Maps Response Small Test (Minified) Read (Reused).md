
----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1209.53 | 0.328756 | 405.279ms | 4390 | 2560 | 331500 | 3461.37 | 0.127361 | 2.02931 | 1(Win) | true |
| Jsonifier (two-stage) | 965.936 | 0.280693 | 494.077ms | 4390 | 4890 | 723775 | 4334.27 | 0.13553 | 2.54518 | 2(Loss) | true |
| Glaze | 900.298 | 0.604401 | 507.9ms | 4390 | 2560 | 2.02231e+06 | 4650.27 | 0.0680867 | 2.73116 | 3(Loss) | true |
| simdjson (ondemand) | 591.972 | 0.427656 | 793.043ms | 4390 | 1280 | 1.17092e+06 | 7072.34 | 0.158818 | 4.16446 | 4(Loss) | true |
