
----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1200.89 | 0.137906 | 9617.25ms | 94653 | 1280 | 1.37544e+07 | 75167.9 | 0.897132 | 2.06084 | 1(Win) | true |
| Jsonifier (two-stage) | 1131.3 | 0.510899 | 5074.82ms | 94653 | 80 | 1.32945e+07 | 79791.2 | 0.423196 | 2.1874 | 2(Loss) | true |
| simdjson (ondemand) | 1011.33 | 0.229364 | 5616.54ms | 94653 | 640 | 2.68234e+07 | 89256.9 | 0.311165 | 2.44723 | 3(Loss) | true |
| Glaze | 926.766 | 0.494716 | 5835.68ms | 94653 | 80 | 1.85751e+07 | 97401.2 | 0.659119 | 2.67064 | 4(Loss) | true |
