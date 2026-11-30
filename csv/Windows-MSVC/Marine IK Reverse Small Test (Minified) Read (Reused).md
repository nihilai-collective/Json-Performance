
----
### Marine IK Reverse Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 610.299 | 0.128114 | 849.977ms | 4604 | 1280 | 108741 | 7194.38 | 0.0195427 | 4.96571 | 1(Win) | true |
| Jsonifier (two-stage) | 538.181 | 0.113972 | 948.398ms | 4604 | 4890 | 422789 | 8158.45 | 0.0782071 | 5.63328 | 2(Loss) | true |
| Glaze | 322.917 | 0.0779925 | 1485.69ms | 4604 | 1280 | 143947 | 13597 | 0.00689441 | 9.39863 | 3(Loss) | true |
| simdjson (ondemand) | 170.988 | 0.0854837 | 2707.98ms | 4604 | 2560 | 1.23352e+06 | 25678.5 | 0.250069 | 17.7581 | 4(Loss) | true |
