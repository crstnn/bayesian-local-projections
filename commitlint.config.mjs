export default {
  extends: ['@commitlint/config-conventional'],
  rules: {
    'scope-enum': [
      2,
      'always',
      ['matlab', 'codegen', 'c', 'api', 'data', 'ui', 'tests', 'ci', 'deploy', 'docs', 'deps', 'release'],
    ],
    'body-max-line-length': [1, 'always', 100],
  },
};
