
----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1613.94 | 0.190037 | 337.981ms | 4857 | 80 | 2379.75 | 2870 | 0 | 1.51586 | 1(Win) | true |
| Glaze | 1170.49 | 0.312712 | 439.84ms | 4857 | 2560 | 392037 | 3957.3 | 1.66087 | 2.09846 | 2(Loss) | true |
| Jsonifier (two-stage) | 1121.36 | 0.301846 | 475.922ms | 4857 | 2560 | 397978 | 4130.7 | 0.354933 | 2.1905 | 3(Loss) | true |
| simdjson (ondemand) | 870.893 | 0.270938 | 605.364ms | 4857 | 2560 | 531601 | 5318.67 | 0.044047 | 2.82618 | 4(Loss) | true |
