import { defineConfig } from 'vitepress'

export default defineConfig({
  title: 'Custom 3D Game Engine',
  description: 'Documentation for the C++20 desktop 3D game engine',
  lang: 'en-US',
  cleanUrls: true,
  lastUpdated: true,
  appearance: 'dark',
  themeConfig: {
    logo: undefined,
    nav: [
      { text: 'Learn', link: '/getting-started/' },
      { text: 'Editor', link: '/editor/' },
      { text: 'Lua', link: '/scripting/' },
      { text: 'Engine', link: '/engine/' },
      { text: 'API', link: '/api/' },
      { text: 'Develop', link: '/development/' }
    ],
    sidebar: [
      {
        text: 'Getting started',
        collapsed: false,
        items: [
          { text: 'Overview', link: '/getting-started/' },
          { text: 'Installation', link: '/getting-started/installation' },
          { text: 'Build and run', link: '/getting-started/building' },
          { text: 'Your first scene', link: '/getting-started/first-scene' }
        ]
      },
      {
        text: 'Editor',
        collapsed: false,
        items: [
          { text: 'Editor overview', link: '/editor/' },
          { text: 'Scene and viewport', link: '/editor/scene-workflow' },
          { text: 'Hierarchy and Inspector', link: '/editor/panels' },
          { text: 'Project browser', link: '/editor/project-browser' },
          { text: 'Preferences and themes', link: '/editor/preferences' },
          { text: 'Shortcuts', link: '/editor/shortcuts' }
        ]
      },
      {
        text: 'Lua scripting',
        collapsed: false,
        items: [
          { text: 'Scripting overview', link: '/scripting/' },
          { text: 'Lua essentials', link: '/scripting/lua-basics' },
          { text: 'Lifecycle and execution', link: '/scripting/lifecycle' },
          { text: 'Game and input API', link: '/scripting/api' },
          { text: 'Examples', link: '/scripting/examples' },
          { text: 'Debugging scripts', link: '/scripting/debugging' },
          { text: 'Adding Lua bindings', link: '/scripting/extending-lua-api' }
        ]
      },
      {
        text: 'Engine',
        collapsed: false,
        items: [
          { text: 'Engine architecture', link: '/engine/' },
          { text: 'Objects and transforms', link: '/engine/objects-and-transforms' },
          { text: 'Components', link: '/engine/components' },
          { text: 'Rendering and cameras', link: '/engine/rendering' },
          { text: 'Scene serialization', link: '/engine/serialization' },
          { text: 'Physics and lighting status', link: '/engine/status-and-limitations' }
        ]
      },
      {
        text: 'API reference',
        collapsed: false,
        items: [
          { text: 'Reference overview', link: '/api/' },
          { text: 'Lua API', link: '/api/lua' },
          { text: 'C++ classes', link: '/api/cpp-classes' },
          { text: 'C++ functions', link: '/api/cpp-functions' }
        ]
      },
      {
        text: 'Development',
        collapsed: false,
        items: [
          { text: 'Developer architecture', link: '/development/' },
          { text: 'Project structure', link: '/development/project-structure' },
          { text: 'Add components', link: '/development/adding-components' },
          { text: 'Add editor functionality', link: '/development/editor-integration' },
          { text: 'Test and build', link: '/development/testing' },
          { text: 'Source maintenance map', link: '/development/source-maintenance' },
          { text: 'Adding features and properties', link: '/development/customization' }
        ]
      },
      {
        text: 'Support',
        collapsed: false,
        items: [
          { text: 'Troubleshooting', link: '/troubleshooting/' },
          { text: 'FAQ', link: '/troubleshooting/faq' }
        ]
      }
    ],
    socialLinks: [
      {
        icon: 'github',
        link: 'https://github.com/IceCreamMsc/custom-3d-game-engine'
      }
    ],
    search: { provider: 'local' },
    outline: { level: [2, 3] },
    docFooter: { prev: true, next: true },
    editLink: {
      pattern: 'https://github.com/IceCreamMsc/custom-3d-game-engine/edit/main/docs/:path'
    },
    footer: {
      message: 'Custom 3D Game Engine documentation',
      copyright: 'Source-verified for the current repository'
    }
  }
})
